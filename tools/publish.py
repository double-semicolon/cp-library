import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.realpath(os.path.join(HERE, ".."))


def git(*a):
    return subprocess.run(["git", "-C", ROOT] + list(a))


def main():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(errors="replace")
    msg = sys.argv[1] if len(sys.argv) > 1 else "update"
    if subprocess.run([sys.executable, os.path.join(HERE, "test.py")]).returncode != 0:
        print("テストが通らないので公開をやめました。")
        sys.exit(1)
    if subprocess.run([sys.executable, os.path.join(HERE, "index.py")]).returncode != 0:
        sys.exit(1)
    git("add", "-A")
    if git("diff", "--cached", "--quiet").returncode == 0:
        print("変更はありません。公開先は最新です。")
        return
    if git("commit", "-q", "-m", msg).returncode != 0:
        sys.exit(1)
    if git("push", "-q").returncode != 0:
        print("push に失敗しました。")
        sys.exit(1)
    print("公開しました。")


main()
