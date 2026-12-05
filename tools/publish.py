import os
import subprocess
import sys

import lib

HERE = lib.HERE
ROOT = lib.ROOT


def git(*a):
    return subprocess.run(["git", "-C", ROOT] + list(a))


def step(name, script, *args):
    print("== " + name, flush=True)
    return subprocess.run([sys.executable, os.path.join(HERE, script)] + list(args)).returncode == 0


def main():
    lib.utf8()
    args = [a for a in sys.argv[1:] if a != "--dry"]
    dry = "--dry" in sys.argv[1:]
    msg = args[0] if args else "update"
    if not step("索引と検索ページを作り直す", "index.py"):
        sys.exit(1)
    if not step("カードの点検", "check.py"):
        print("点検で NG が出たので公開をやめました。")
        sys.exit(1)
    if not step("テスト", "test.py"):
        print("テストが通らないので公開をやめました。")
        sys.exit(1)
    if dry:
        print("確認だけで終わりました（--dry）。")
        return
    git("add", "-A")
    if git("diff", "--cached", "--quiet").returncode == 0:
        print("変更はありません。公開先は最新です。")
        return
    cmd = ["commit", "-q", "-m", msg]
    for extra in args[1:]:
        cmd += ["-m", extra]
    if git(*cmd).returncode != 0:
        sys.exit(1)
    if git("push", "-q").returncode != 0:
        print("push に失敗しました。")
        sys.exit(1)
    print("公開しました。")


main()
