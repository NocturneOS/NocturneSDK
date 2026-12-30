import os
import pathlib
import subprocess
import sys
import shutil

from . import arguments, git, cache, log, host
from .tools import TOOLS, HIDDEN_TOOLS

VERSION = "0.5.0"

TOOLS_SOURCES_DIR = "thirdparty"


def ensure_packages_downloaded(args: arguments.BuildArguments):
    os.makedirs(TOOLS_SOURCES_DIR, exist_ok=True)
    os.chdir(TOOLS_SOURCES_DIR)

    for tool in args.tools:
        tool_desc = TOOLS.get(tool)

        if tool_desc is None:
            log.error(f"unknown tool `{tool}`")
            sys.exit(1)

        if not tool_desc.is_local():
            if pathlib.Path(tool_desc.source_dir).exists():
                log.note(f"tool: {tool} is already downloaded")
                continue

            tool_url = tool_desc.url

            log.note(
                f"tool: Downloading {tool} -> {tool_url} into {tool_desc.source_dir}"
            )

            git.clone(
                tool_url,
                branch=tool_desc.git_branch,
                shallow=True,
                output=tool_desc.source_dir,
            )

    os.chdir("..")


# Replaces unresolved formats in URL for each tool.
def resolve_tools(args: arguments.BuildArguments):
    for tool in TOOLS:
        tool_desc = TOOLS[tool]

        flags = {"IN_SDK_SOURCE": args.sdk_source}

        tool_desc.url = tool_desc.url.format(**flags)


def update_caches(args: arguments.BuildArguments):
    build_dirs = [f"build-{target}" for target in args.targets]

    for [cur_dir, target] in zip(build_dirs, args.targets):
        rpath = pathlib.Path(cur_dir)

        for tool in args.clean:
            log.warning(f"tool: cleaning tool {tool}/{target}")

            shutil.rmtree(rpath / tool, ignore_errors=True)

            # Clean state of the removed dir
            bcache = cache.BuildCache(rpath)

            bcache.reset_state(tool)

        for tool in args.reconfigure:
            log.warning(f"tool: resetting state for tool {tool}/{target}")

            bcache = cache.BuildCache(rpath)

            bcache.reset_state(tool)


def ensure_build_dirs_exist(dirs: list[str]):
    for cur_dir in dirs:
        os.makedirs(cur_dir, exist_ok=True)


def begin(args: arguments.BuildArguments):
    real_prefix = os.path.abspath(args.prefix)

    orig_dir = os.getcwd()

    log.note("NocturneSDK build & installation tool")

    if host.check_tools():
        sys.exit(1)

    resolve_tools(args)

    ensure_packages_downloaded(args)

    if args.download_only:
        return

    if not pathlib.Path(args.build_dir).exists():
        log.note(
            f"note: Build directory (`{args.build_dir}`) doesn't exist, creating it..."
        )
        os.makedirs(args.build_dir)

    os.chdir(args.build_dir)

    # Start build

    binutils_targets = [target + "-nocturne-elf" for target in args.targets]

    # Each target will have its own build directory
    build_dirs = [f"build-{target}" for target in args.targets]

    ensure_build_dirs_exist(build_dirs)

    update_caches(args)

    for [cur_dir, cur_target, raw_target_name] in zip(
        build_dirs, binutils_targets, args.targets
    ):
        os.chdir(cur_dir)

        bcache = cache.BuildCache(".")

        # Sort tools by their priority to build SDK in right order
        tools = sorted(
            {
                tool: TOOLS[tool]
                for tool in [*args.tools, *HIDDEN_TOOLS]
                if TOOLS.get(tool) is not None
            },
            key=lambda x: TOOLS[x].priority,
        )

        for tool_name in tools:
            tool = TOOLS[tool_name]

            os.makedirs(tool_name, exist_ok=True)
            os.chdir(tool_name)

            input_flags = {
                "IN_PREFIX": args.prefix,
                "IN_JOBS": args.jobs,
                "IN_GNU_TARGET": cur_target,
                "IN_RAW_TARGET": raw_target_name,
                "IN_GCC_LANGS": ",".join(args.gcc_langs),
                "IN_SDK_SOURCE": args.sdk_source,
                "IN_TARGET_BITS": 32 if raw_target_name == "i586" else 64,
            }

            if not bcache.is_configured(tool_name):
                log.note(f"{tool_name}/{raw_target_name}: configuring")

                configure_env = os.environ.copy()
                configure_env["PATH"] = f"{args.prefix}/bin:{configure_env['PATH']}"

                flags = tool.configure_flags

                formatted_flags = [flag.format(**input_flags) for flag in flags]

                if tool.build_system == "configure_make":
                    local_prefix = real_prefix

                    if tool.install_postfix is not None:
                        local_prefix += tool.install_postfix.format(**input_flags)

                    command = [
                        f"{orig_dir}/{TOOLS_SOURCES_DIR}/{tool.source_dir}/configure",
                        *formatted_flags,
                        "--prefix",
                        local_prefix,
                    ]
                elif tool.build_system == "cmake":
                    if tool_name == "sdk":
                        src_path = tool.url
                    else:
                        src_path = f"{orig_dir}/{TOOLS_SOURCES_DIR}/{tool.source_dir}"

                    if tool.configure_subdir:
                        src_path += f"/{tool.configure_subdir}"

                    command = [
                        "cmake",
                        "-S",
                        src_path,
                        "-B",
                        pathlib.Path().cwd().as_posix(),
                        *formatted_flags,
                    ]

                else:
                    raise Exception(f"Unknown build system: {tool.build_system}")

                retcode = subprocess.call(command, env=configure_env)

                if retcode != 0:
                    raise Exception(f"Failed to configure {tool_name}")

                bcache.mark_tool_as_configured(tool_name)

            log.ok(f"{tool_name}/{raw_target_name}: configured")

            if not bcache.is_built(tool_name):
                log.note(f"{tool_name}/{raw_target_name}: building")

                if tool.build_system == "configure_make":
                    commands = [["make", "-j", str(args.jobs)]]
                elif tool.build_system == "cmake":
                    commands = [["cmake", "--build", ".", "-j", str(args.jobs)]]

                if tool.build_commands:
                    commands = [
                        [c.format(**input_flags) for c in cmd]
                        for cmd in tool.build_commands
                    ]

                for command in commands:
                    print(f"{tool_name}: running build command: {' '.join(command)}")

                    retcode = subprocess.call(command)

                    if retcode != 0:
                        raise Exception(f"Failed to build {tool_name}")

                bcache.mark_tool_as_built(tool_name)

            log.ok(f"{tool_name}/{raw_target_name}: built")

            if (not bcache.is_installed(tool_name)) and (not args.no_install):
                log.note(f"{tool_name}/{raw_target_name}: installing")

                if tool.build_system == "configure_make":
                    commands = [
                        [
                            "make",
                            "install",
                        ]
                    ]
                elif tool.build_system == "cmake":
                    prefix = args.prefix

                    if tool.install_postfix is not None:
                        prefix += "/" + tool.install_postfix.format(**input_flags)

                    commands = [["cmake", "--install", ".", "--prefix", prefix]]

                if tool.install_commands:
                    commands = [
                        [c.format(**input_flags) for c in cmd]
                        for cmd in tool.install_commands
                    ]

                for command in commands:
                    log.note(
                        f"{tool_name}/{raw_target_name}: running install command: {
                            ' '.join(command)
                        }"
                    )

                    retcode = subprocess.call(command)

                    if retcode != 0:
                        raise Exception(f"Failed to install {tool_name}")

                bcache.mark_tool_as_installed(tool_name)

            log.ok(f"{tool_name}/{raw_target_name}: installed")

            os.chdir("..")

        os.chdir("..")

    os.chdir(orig_dir)

    if args.pack:
        from . import pack

        out_fname = f"nocturne-sdk-{VERSION}.tar.xz"

        abspath = pathlib.Path(os.curdir).absolute()

        log.note(f"Packing {args.prefix} into {abspath / out_fname}")

        os.chdir(args.prefix + "/../")

        # print(args.prefix, os.curdir)

        pack.pack_directory(".", abspath.as_posix() + f"/{out_fname}")

        os.chdir(orig_dir)
