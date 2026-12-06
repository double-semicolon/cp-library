import http.server
import json
import os
import shutil
import subprocess
import sys
import tempfile
import threading
import time

import find
import index
import lib

QUERIES = [
    "セグ木 最大", "転倒数", "bitDP", "max_right", "multiset 1個だけ消す", "にぶたん", "ＵＦ", "ダイクストラ", "回文", "平方数",
    "最短 経路 個数", "mex", "期待値", "辞書順 最小", "区間 塗る", "上書き", "木 直径", "二項係数 nCr", "約数 列挙", "しゃくとり",
    "尺取り 区間 個数", "floor_div", "円形", "マンハッタン", "行列 累乗", "ゼータ変換", "全方位", "閉路 1つ", "K 番目", "締め切り",
    "存在しない言葉あいうえお", "セグ木 存在しない言葉あいうえお", "priority_queue", "lower_bound", "インタラクティブ", "xor 基底", "部分和", "最小費用流", "Union-Find", "スライド 最小",
    "最大値を最小化したい", "隣り合う文字がすべて異なる", "塗るたびに答えよ", "連結かどうか判定", "ぬ",
]
BROWSERS = [
    r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
    r"C:\Program Files\Microsoft\Edge\Application\msedge.exe",
    r"C:\Program Files\Google\Chrome\Application\chrome.exe",
    "/usr/bin/chromium",
    "/usr/bin/google-chrome",
]
HOOK = r"""<script>
window.SELFTEST = function () {
  const out = { q: {}, bad: [] };
  for (const q of QS) {
    let r = search(q, false);
    if (!r.length) r = search(q, true);
    if (!r.length) r = near(q);
    out.q[q] = r.slice(0, 8).map(([got, score, c, lines]) => [c.p, score, lines.slice(0, 3).map(x => x[0]).sort((a, b) => a - b)]);
  }
  for (const c of CARDS) {
    try {
      const h = render(c);
      const d = document.createElement("div");
      d.innerHTML = h;
      const n = (c.x.match(/^```/gm) || []).length / 2;
      if (d.querySelectorAll("pre").length !== n) out.bad.push(c.p + ": pre " + d.querySelectorAll("pre").length + " != " + n);
      const rows = c.lines.slice(c.body).filter((s, i) => s.trimStart().startsWith("|") && !/^[|\-: ]+$/.test(s)).length;
      if (d.querySelectorAll("tr").length !== rows) out.bad.push(c.p + ": tr " + d.querySelectorAll("tr").length + " != " + rows);
      for (const a of d.querySelectorAll("a")) {
        const u = a.getAttribute("href");
        if (!u.startsWith("#") && !/^[a-z]+:/.test(u) && u.endsWith(".md") && u !== "INDEX.md" && u !== "README.md") out.bad.push(c.p + ": link " + u);
      }
      if (/\u0001|\u0002/.test(d.textContent)) out.bad.push(c.p + ": token");
    } catch (e) {
      out.bad.push(c.p + ": " + e);
    }
  }
  fetch("/result", { method: "POST", body: JSON.stringify(out) });
};
</script>
"""


def expect():
    cs = lib.cards(with_start=True)
    syn = find.synonyms()
    out = {}
    for q in QUERIES:
        r = find.search(q, cs, syn)
        if not r:
            r = find.search(q, cs, syn, partial=True)
        if not r:
            r = find.near(q, cs)
        out[q] = [[c.path, s, sorted(x[0] for x in lines[:3])] for s, c, lines in r[:8]]
    return out


def run_page(exe, page):
    box = {}
    done = threading.Event()

    class H(http.server.BaseHTTPRequestHandler):
        def do_GET(self):
            body = page.encode("utf-8") if self.path.startswith("/t.html") else b""
            self.send_response(200 if body else 404)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_POST(self):
            box["got"] = self.rfile.read(int(self.headers.get("Content-Length", "0"))).decode("utf-8")
            self.send_response(200)
            self.send_header("Content-Length", "0")
            self.end_headers()
            done.set()

        def log_message(self, *a):
            pass

    srv = http.server.ThreadingHTTPServer(("127.0.0.1", 0), H)
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    d = tempfile.mkdtemp()
    proc = subprocess.Popen([exe, "--headless=new", "--disable-gpu", "--no-first-run", "--user-data-dir=" + os.path.join(d, "prof"), "http://127.0.0.1:" + str(srv.server_address[1]) + "/t.html"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    done.wait(90)
    if os.name == "nt":
        subprocess.run(["taskkill", "/PID", str(proc.pid), "/T", "/F"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    else:
        proc.terminate()
    srv.shutdown()
    for _ in range(20):
        shutil.rmtree(d, ignore_errors=True)
        if not os.path.exists(d):
            break
        time.sleep(0.3)
    return box.get("got")


def main():
    lib.utf8()
    exe = next((b for b in BROWSERS if os.path.exists(b)), None)
    if exe is None:
        print("ブラウザが見つからないので、検索ページの確認は飛ばしました")
        return
    page = index.build()["search.html"]
    hook = HOOK.replace("QS", json.dumps(QUERIES, ensure_ascii=False))
    k = page.index("<script>")
    raw = run_page(exe, page[:k] + hook + page[k:])
    if raw is None:
        print("NG 検索ページのスクリプトが最後まで動かなかった")
        sys.exit(1)
    got = json.loads(raw)
    exp = expect()
    ng = 0
    for q in QUERIES:
        if got["q"].get(q) != exp[q]:
            ng += 1
            print("NG 「" + q + "」の結果が find.py と違う")
            print("   find.py : " + str(exp[q][:3]))
            print("   ページ  : " + str(got["q"].get(q, [])[:3]))
    for b in got["bad"]:
        ng += 1
        print("NG 表示: " + b)
    if ng:
        sys.exit(1)
    print("検索ページは find.py と同じ結果（" + str(len(QUERIES)) + " 個の言葉）、全カードの表示も問題なし")


if __name__ == "__main__":
    main()
