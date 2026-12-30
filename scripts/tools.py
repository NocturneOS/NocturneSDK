from dataclasses import dataclass, field


@dataclass
class Tool:
    url: str
    configure_flags: list[str] | None
    priority: int

    optional: bool = field(default=False)
    git_branch: str = field(default="nocturne")
    build_system: str = field(default="configure_make")

    source_dir: str | None = field(default=None)

    install_postfix: str | None = field(default=None)

    build_commands: list[list[str]] | None = field(default=None)
    install_commands: list[list[str]] | None = field(default=None)
    configure_subdir: str | None = field(default=None)

    def __post_init__(self):
        if self.source_dir is None:
            self.source_dir = self.url.split("/")[-1]

    def is_local(self) -> bool:
        return not self.url.startswith("http")


TOOLS = {
    "binutils_bare": Tool(
        url="https://github.com/NocturneOS/binutils-gdb",
        source_dir="binutils-gdb",
        configure_flags=[
            "--target={IN_GNU_TARGET}",
            "--disable-gdb",
            "--disable-nls",
            "--disable-shared",
            "--disable-python",
            "--disable-gdbserver",
            "--disable-docs",
            "--disable-tests",
            "--disable-werror",
        ],
        priority=0,
    ),
    "gcc_bare": Tool(
        url="https://github.com/NocturneOS/gcc",
        source_dir="gcc",
        configure_flags=[
            "--target={IN_GNU_TARGET}",
            "--enable-languages=c",
            "--disable-libssp",
            "--disable-libquadmath",
            "--disable-tests",
            "--disable-bootstrap",
            "--disable-libstdcxx",
            "--disable-libgcc",
        ],
        priority=1,
    ),
    "sdk": Tool(
        url="{IN_SDK_SOURCE}",
        source_dir="sdk",
        build_system="cmake",
        configure_flags=[
            "-DCMAKE_TOOLCHAIN_FILE=nocturne{IN_TARGET_BITS}.cmake",
            "-DCMAKE_C_COMPILER_WORKS=1",
            "-DCMAKE_CXX_COMPILER_WORKS=1",
        ],
        install_postfix="{IN_GNU_TARGET}/sysroot/usr",
        priority=2,
    ),
    "binutils": Tool(
        url="https://github.com/NocturneOS/binutils-gdb.git",
        source_dir="binutils-gdb",
        configure_flags=[
            "--target={IN_GNU_TARGET}",
            "--disable-gdb",
            "--disable-python",
            "--disable-gdbserver",
            "--disable-docs",
            "--disable-tests",
            "--disable-werror",
            "--with-build-sysroot={IN_PREFIX}/{IN_GNU_TARGET}/sysroot",
        ],
        priority=50,
    ),
    "gcc": Tool(
        url="https://github.com/NocturneOS/gcc.git",
        source_dir="gcc",
        configure_flags=[
            "--target={IN_GNU_TARGET}",
            "--enable-languages={IN_GCC_LANGS}",
            "--disable-libssp",
            "--disable-nls",
            "--disable-gcov",
            "--disable-libquadmath",
            "--disable-tests",
            "--disable-bootstrap",
            "--without-headers",
            "--disable-shared",
            "--disable-multilib",
            "--with-sysroot={IN_PREFIX}/{IN_GNU_TARGET}/sysroot",
            "--with-gxx-libcxx-include-dir={IN_PREFIX}/{IN_GNU_TARGET}/sysroot/usr/include/c++/v1",
        ],
        build_commands=[
            ["make", "-j", "{IN_JOBS}", "all-gcc"],
            ["make", "-j", "{IN_JOBS}", "all-target-libgcc"],
            # ["make", "-j", "{IN_JOBS}", "all-target-libstdc++-v3"],
        ],
        install_commands=[
            ["make", "install-gcc"],
            ["make", "install-target-libgcc"],
            # ["make", "install-target-libstdc++-v3"],
        ],
        priority=51,
    ),
    "libcpp": Tool(
        optional=True,
        url="https://github.com/NocturneOS/llvm-project.git",
        # git_branch="main",
        source_dir="llvm-project",
        build_system="cmake",
        configure_subdir="runtimes",
        configure_flags=[
            "-DCMAKE_C_COMPILER={IN_GNU_TARGET}-gcc",
            "-DCMAKE_CXX_COMPILER={IN_GNU_TARGET}-g++",
            "-DCMAKE_C_COMPILER_WORKS=1",
            "-DCMAKE_CXX_COMPILER_WORKS=1",
            "-DLLVM_ENABLE_RUNTIMES='libcxx;libcxxabi'",
            "-DLIBCXXABI_USE_LLVM_UNWINDER=OFF",
            "-DLIBCXXABI_ENABLE_THREADS=OFF",
            "-DLIBCXXABI_ENABLE_SHARED=OFF",
            "-DLIBCXX_ENABLE_SHARED=OFF",
            "-DLIBCXX_ENABLE_EXCEPTIONS=OFF",
            "-DLIBCXX_INCLUDE_TESTS=OFF",
            "-DLIBCXX_ENABLE_THREADS=off",
            "-DLIBCXX_ENABLE_WIDE_CHARACTERS=OFF",
            "-DLIBCXX_ENABLE_RANDOM_DEVICE=OFF",
            "-DLIBCXX_ENABLE_LOCALIZATION=OFF",
            "-DLIBCXX_ENABLE_FILESYSTEM=OFF",
            "-DLIBCXX_ENABLE_MONOTONIC_CLOCK=OFF",
            "-DLIBCXX_ENABLE_ABI_LINKER_SCRIPT=OFF",
        ],
        install_postfix="{IN_GNU_TARGET}/sysroot/usr",
        # libcpp needs the target g++ but it's installed by "gcc" tool, not "gcc_bare".
        priority=52,
    ),
}

# These tools are not visible in the `--help` and can't be selected,
# because it's a required part of build
HIDDEN_TOOLS = ["binutils_bare", "gcc_bare", "sdk"]

AVAILABLE_TOOLS = [tool for tool in TOOLS if (tool not in HIDDEN_TOOLS)]

DEFAULT_TOOLS = [tool for tool in AVAILABLE_TOOLS if not TOOLS[tool].optional]
