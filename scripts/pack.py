import subprocess as sp


def pack_directory(dir: str, out: str):
    sp.call(["tar", "cfJ", out, dir])
