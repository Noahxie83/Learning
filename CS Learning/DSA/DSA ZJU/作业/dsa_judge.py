# -*- coding: utf-8 -*-
"""
VS Code Jupyter ZJU DSA 刷题编译运行与自动判题引擎（支持 C++17 与 C11）
-------------------------------------------------------------------------
用法（在 Notebook 顶部运行一次初始化代码格即可）：
    import dsa_judge
    dsa_judge.check_env()

之后在任意代码格首行写魔法指令：
    %%cpp Q01_01                    # 用 C++17 编译并跑完该题全部测试用例
    %%c Q01_03                      # 用 C11 编译并跑完该题全部测试用例（适合 C 语言或函数题）
    %%cpp --stdin "6\\n-2 11 -4"    # 自定义输入运行一次（%%c --stdin 同理）
    %%cpp --strict-ws Q04_01        # 开启逐字节严格空白校验

说明：
    - 编程题：编写完整程序（含 main）。
    - 函数题（Q01_03、Q02_01、Q03_07）：只需编写规定函数，判题引擎会自动嵌入 PTA 裁判测试程序。

常用辅助函数：
    dsa_judge.check_env()           # 检查 g++ / gcc 与题库状态
    dsa_judge.list_problems()       # 查看 37 道题目录与通过状态
    dsa_judge.show_cases('Q01_01')  # 查看某题的测试样例
    dsa_judge.progress()            # 查看各章节刷题通过进度
    dsa_judge.reset_progress()      # 清空本地刷题进度记录
"""

from __future__ import annotations

import html
import json
import os
import random
import re
import shlex
import shutil
import subprocess
import tempfile
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

BASE_DIR = Path(__file__).resolve().parent
CASES_DIR = BASE_DIR / "cases"
PROGRESS_FILE = BASE_DIR / ".progress.json"

DEFAULT_GPP_CANDIDATES = [
    r"C:\msys64\ucrt64\bin\g++.exe",
    r"C:\msys64\mingw64\bin\g++.exe",
]

DEFAULT_GCC_CANDIDATES = [
    r"C:\msys64\ucrt64\bin\gcc.exe",
    r"C:\msys64\mingw64\bin\gcc.exe",
]

CPP_FLAGS = [
    "-std=c++17",
    "-O2",
    "-Wall",
    "-Wextra",
    "-fdiagnostics-color=never",
]

C_FLAGS = [
    "-std=c11",
    "-O2",
    "-Wall",
    "-Wextra",
    "-fdiagnostics-color=never",
]

_CASES_CACHE: Optional[Dict[str, Dict[str, Any]]] = None
_DRIVER_MARKER = "/* __USER_CODE__ */"


def _find_compiler(lang: str) -> str:
    if lang == "c":
        cands, exe_name = DEFAULT_GCC_CANDIDATES, "gcc"
    else:
        cands, exe_name = DEFAULT_GPP_CANDIDATES, "g++"
    for cand in cands:
        if os.path.isfile(cand):
            return cand
    found = shutil.which(exe_name)
    if found:
        return found
    raise FileNotFoundError(
        f"未找到 {exe_name} 编译器！请确认 MSYS2 bin 目录存在或已将 {exe_name} 加入系统 PATH。"
    )


def load_all_cases(force_reload: bool = False) -> Dict[str, Dict[str, Any]]:
    global _CASES_CACHE
    if _CASES_CACHE is not None and not force_reload:
        return _CASES_CACHE
    all_cases: Dict[str, Dict[str, Any]] = {}
    if CASES_DIR.is_dir():
        for jf in sorted(CASES_DIR.glob("*.json")):
            data = json.loads(jf.read_text(encoding="utf-8"))
            if isinstance(data, dict):
                for qid, meta in data.items():
                    all_cases[qid] = meta
    _CASES_CACHE = all_cases
    return all_cases


def _materialize_case(tc: Dict[str, Any]) -> Tuple[str, str, str]:
    """Return (stdin_text, expected_out, display_desc) for static or generated stress cases."""
    gen = tc.get("gen")
    if not gen:
        return tc.get("in", ""), tc.get("out", ""), ""

    gtype = gen.get("type")
    if gtype == "max_subseq":
        n = int(gen["n"])
        seed = int(gen.get("seed", 42))
        lo = int(gen.get("lo", -1000))
        hi = int(gen.get("hi", 1000))
        rng = random.Random(seed)
        arr = [rng.randint(lo, hi) for _ in range(n)]
        best = 0
        cur = 0
        for x in arr:
            cur += x
            if cur > best:
                best = cur
            elif cur < 0:
                cur = 0
        stdin_text = f"{n}\n" + " ".join(map(str, arr)) + "\n"
        return stdin_text, f"{best}\n", f"（自动生成大规模用例：N={n}，区间[{lo}, {hi}]，seed={seed}）"

    if gtype == "sort_array":
        n = int(gen["n"])
        seed = int(gen.get("seed", 42))
        mode = gen.get("mode", "random")
        rng = random.Random(seed)
        if mode == "random":
            arr = [rng.randint(-10**9, 10**9) for _ in range(n)]
        elif mode == "reversed":
            arr = list(range(n, 0, -1))
        elif mode == "nearly_sorted":
            arr = list(range(n))
            for _ in range(max(1, n // 200)):
                i = rng.randrange(n)
                j = rng.randrange(n)
                arr[i], arr[j] = arr[j], arr[i]
        elif mode == "small_range":
            arr = [rng.randint(0, 1000) for _ in range(n)]
        else:
            arr = list(range(n))
        expected = " ".join(map(str, sorted(arr))) + "\n"
        stdin_text = f"{n}\n" + " ".join(map(str, arr)) + "\n"
        return stdin_text, expected, f"（自动生成大规模用例：N={n}，模式={mode}，seed={seed}）"

    if gtype == "swap_zero":
        n = int(gen["n"])
        seed = int(gen.get("seed", 42))
        rng = random.Random(seed)
        arr = list(range(n))
        rng.shuffle(arr)
        visited = [False] * n
        swaps = 0
        for i in range(n):
            if visited[i] or arr[i] == i:
                visited[i] = True
                continue
            cycle_len = 0
            has_zero = False
            cur = i
            while not visited[cur]:
                visited[cur] = True
                if cur == 0:
                    has_zero = True
                cur = arr[cur]
                cycle_len += 1
            swaps += (cycle_len - 1) if has_zero else (cycle_len + 1)
        stdin_text = f"{n}\n" + " ".join(map(str, arr)) + "\n"
        return stdin_text, f"{swaps}\n", f"（自动生成大规模用例：N={n} 随机排列，seed={seed}）"

    if gtype == "kmp_stress":
        n = int(gen.get("n", 100000))
        m = int(gen.get("m", 50000))
        s = "a" * (n - 1) + "b"
        p1 = "a" * (m - 1) + "b"
        p2 = "a" * (m - 1) + "c"
        p3 = "a" * m
        stdin_text = f"{s}\n3\n{p1}\n{p2}\n{p3}\n"
        out_lines = [p1, "Not Found", s]
        return stdin_text, "\n".join(out_lines) + "\n", f"（自动生成 KMP 卡暴力用例：|S|={n}，|P|={m}，3 个模式串）"

    raise ValueError(f"未知的测试用例生成器类型: {gtype}")


def _normalize_output(text: str, strict_ws: bool = False) -> str:
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    if strict_ws:
        return text
    lines = [ln.rstrip(" \t") for ln in text.split("\n")]
    while lines and lines[-1] == "":
        lines.pop()
    return "\n".join(lines)


def _outputs_match(expected: str, actual: str, strict_ws: bool = False, float_tol: Optional[float] = None) -> bool:
    exp_n = _normalize_output(expected, strict_ws=strict_ws)
    act_n = _normalize_output(actual, strict_ws=strict_ws)
    if exp_n == act_n:
        return True
    if float_tol is not None:
        exp_lines = exp_n.split("\n")
        act_lines = act_n.split("\n")
        if len(exp_lines) != len(act_lines):
            return False
        for el, al in zip(exp_lines, act_lines):
            etoks = el.split()
            atoks = al.split()
            if len(etoks) != len(atoks):
                return False
            for et, at in zip(etoks, atoks):
                if et == at:
                    continue
                try:
                    if abs(float(et) - float(at)) > float_tol:
                        return False
                except ValueError:
                    return False
        return True
    return False


def _creation_flags() -> int:
    return getattr(subprocess, "CREATE_NO_WINDOW", 0)


def compile_source(source_code: str, work_dir: str, lang: str = "cpp") -> Tuple[bool, str, str]:
    """Compile C++17 or C11 source code. Returns (ok, exe_path, compiler_output)."""
    compiler = _find_compiler(lang)
    ext = ".c" if lang == "c" else ".cpp"
    flags = list(C_FLAGS if lang == "c" else CPP_FLAGS)
    src_path = os.path.join(work_dir, f"main{ext}")
    exe_path = os.path.join(work_dir, "main.exe" if os.name == "nt" else "main")
    with open(src_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(source_code)
        if not source_code.endswith("\n"):
            f.write("\n")

    cmd = [compiler] + flags + [src_path, "-o", exe_path]
    if lang == "c":
        cmd.append("-lm")

    proc = subprocess.run(
        cmd,
        cwd=work_dir,
        capture_output=True,
        creationflags=_creation_flags(),
    )
    stderr = proc.stderr.decode("utf-8", errors="replace").strip()
    stdout = proc.stdout.decode("utf-8", errors="replace").strip()
    diag = "\n".join(x for x in (stdout, stderr) if x)
    diag = diag.replace(src_path, f"main{ext}")
    return proc.returncode == 0, exe_path, diag


def run_exe(exe_path: str, stdin_text: str = "", timeout_sec: float = 3.0) -> Dict[str, Any]:
    with tempfile.TemporaryDirectory(prefix="dsajudge_run_") as run_dir:
        t0 = time.perf_counter()
        try:
            proc = subprocess.run(
                [exe_path],
                input=stdin_text.encode("utf-8"),
                cwd=run_dir,
                capture_output=True,
                timeout=timeout_sec,
                creationflags=_creation_flags(),
            )
            elapsed_ms = (time.perf_counter() - t0) * 1000.0
            return {
                "timeout": False,
                "returncode": proc.returncode,
                "stdout": proc.stdout.decode("utf-8", errors="replace"),
                "stderr": proc.stderr.decode("utf-8", errors="replace"),
                "elapsed_ms": elapsed_ms,
            }
        except subprocess.TimeoutExpired:
            elapsed_ms = (time.perf_counter() - t0) * 1000.0
            return {
                "timeout": True,
                "returncode": -1,
                "stdout": "",
                "stderr": f"运行超时（超过 {timeout_sec:.1f} 秒，请检查算法复杂度或是否存在死循环）",
                "elapsed_ms": elapsed_ms,
            }


def _strip_comments(code: str) -> str:
    code = re.sub(r"/\*.*?\*/", " ", code, flags=re.DOTALL)
    code = re.sub(r"//[^\n]*", " ", code)
    return code


def _check_required_symbols(source_code: str, required_symbols: List[str]) -> List[str]:
    if not required_symbols:
        return []
    cleaned = _strip_comments(source_code)
    return [sym for sym in required_symbols if not re.search(r"\b" + re.escape(sym) + r"\b", cleaned)]


def _record_progress(qid: str, passed: bool, warnings_count: int, lang: str) -> None:
    try:
        data: Dict[str, Any] = {}
        if PROGRESS_FILE.is_file():
            data = json.loads(PROGRESS_FILE.read_text(encoding="utf-8"))
        prev = data.get(qid, {})
        data[qid] = {
            "passed": bool(passed or prev.get("passed", False)),
            "last_passed": bool(passed),
            "lang": lang,
            "zero_warnings": bool(warnings_count == 0) if passed else prev.get("zero_warnings", False),
            "attempts": int(prev.get("attempts", 0)) + 1,
            "updated_at": time.strftime("%Y-%m-%d %H:%M:%S"),
        }
        PROGRESS_FILE.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
    except Exception:
        pass


def judge_code(
    qid: str,
    source_code: str,
    lang: str = "cpp",
    strict_ws: bool = False,
    record: bool = True,
    timeout_sec: float = 3.0,
) -> Dict[str, Any]:
    cases_db = load_all_cases()
    if qid not in cases_db:
        return {
            "qid": qid,
            "lang": lang,
            "error": f"未找到题号 '{qid}' 的测试集，请检查题号拼写。",
            "compiled": False,
            "passed": False,
            "warnings": "",
            "results": [],
        }

    meta = cases_db[qid]
    mode = meta.get("mode", "program")
    driver = meta.get("driver", "")
    test_cases = meta.get("cases", [])
    float_tol = meta.get("float_tol")
    req_syms = meta.get("required_symbols", [])
    missing_syms = _check_required_symbols(source_code, req_syms)

    if lang == "c" and meta.get("cpp_only"):
        return {
            "qid": qid,
            "lang": lang,
            "error": f"题号 '{qid}' 的裁判测试程序已统一为 C++17，请改用 %%cpp {qid} 提交。",
            "compiled": False,
            "passed": False,
            "warnings": "",
            "results": [],
        }
    if mode == "function" and driver:
        if _DRIVER_MARKER not in driver:
            return {
                "qid": qid,
                "lang": lang,
                "error": f"题号 '{qid}' 的裁判测试程序缺少嵌入标记 {_DRIVER_MARKER}。",
                "compiled": False,
                "passed": False,
                "warnings": "",
                "results": [],
            }
        full_source = driver.replace(_DRIVER_MARKER, source_code)
    else:
        full_source = source_code

    with tempfile.TemporaryDirectory(prefix="dsajudge_build_") as build_dir:
        ok, exe_path, diag = compile_source(full_source, build_dir, lang=lang)
        if not ok:
            if record:
                _record_progress(qid, False, 1, lang)
            return {
                "qid": qid,
                "title": meta.get("title", ""),
                "lang": lang,
                "mode": mode,
                "compiled": False,
                "passed": False,
                "compile_error": diag,
                "warnings": "",
                "missing_symbols": missing_syms,
                "results": [],
            }

        results = []
        all_pass = True
        for idx, tc in enumerate(test_cases, 1):
            stdin_text, expected_out, gen_desc = _materialize_case(tc)
            tc_timeout = float(tc.get("timeout", meta.get("timeout", timeout_sec)))
            run_res = run_exe(exe_path, stdin_text=stdin_text, timeout_sec=tc_timeout)
            stdout_ok = _outputs_match(expected_out, run_res["stdout"], strict_ws=strict_ws, float_tol=float_tol)
            case_ok = (not run_res["timeout"]) and (run_res["returncode"] == 0) and stdout_ok
            if not case_ok:
                all_pass = False

            status = "PASS"
            if run_res["timeout"]:
                status = "TLE"
            elif run_res["returncode"] != 0:
                status = f"RE({run_res['returncode']})"
            elif not case_ok:
                status = "WA"

            results.append(
                {
                    "index": idx,
                    "name": tc.get("name", f"用例 {idx}"),
                    "status": status,
                    "passed": case_ok,
                    "in": gen_desc if gen_desc else stdin_text,
                    "expected": f"{gen_desc}\n{expected_out[:200]}" if (gen_desc and len(expected_out) > 200) else expected_out,
                    "actual": run_res["stdout"],
                    "stderr": run_res["stderr"],
                    "elapsed_ms": run_res["elapsed_ms"],
                }
            )

        warnings_count = 1 if diag.strip() else 0
        if record:
            _record_progress(qid, all_pass, warnings_count, lang)

        return {
            "qid": qid,
            "title": meta.get("title", ""),
            "lang": lang,
            "mode": mode,
            "compiled": True,
            "passed": all_pass,
            "compile_error": "",
            "warnings": diag,
            "missing_symbols": missing_syms,
            "results": results,
        }


def _display_html(html_str: str, fallback_text: str) -> None:
    try:
        from IPython import get_ipython
        from IPython.display import HTML, display

        if get_ipython() is not None:
            display(HTML(html_str))
            return
    except Exception:
        pass
    print(fallback_text)


def _fmt_pre(text: str, max_len: int = 800) -> str:
    if text == "":
        return "<em>(空)</em>"
    shown = text if len(text) <= max_len else text[:max_len] + f"\n... (已截断，共 {len(text)} 字符)"
    return (
        "<pre style='margin:4px 0;padding:6px 8px;border-radius:4px;"
        "background:rgba(127,127,127,0.12);white-space:pre-wrap;"
        f"font-family:Consolas,monospace;font-size:12px;'>{html.escape(shown)}</pre>"
    )


def _render_judge_report(report: Dict[str, Any]) -> None:
    if report.get("error"):
        msg = report["error"]
        _display_html(
            f"<div style='padding:10px 14px;border-left:4px solid #d9534f;background:rgba(217,83,79,0.12);border-radius:4px;'>❌ {html.escape(msg)}</div>",
            f"[ERROR] {msg}",
        )
        return

    qid = report["qid"]
    title = report.get("title", "")
    lang_label = "C11" if report.get("lang") == "c" else "C++17"
    mode_label = "（函数题 · 已自动嵌入裁判程序）" if report.get("mode") == "function" else ""
    header_title = f"{qid} {title}{mode_label}".strip()

    if not report["compiled"]:
        err = report["compile_error"]
        html_out = (
            "<div style='padding:10px 14px;border-left:4px solid #d9534f;background:rgba(217,83,79,0.12);border-radius:4px;'>"
            f"<strong>❌ 编译失败（{lang_label}）— {html.escape(header_title)}</strong>"
            f"{_fmt_pre(err, 3000)}"
            "</div>"
        )
        _display_html(html_out, f"[CE/{lang_label}] {header_title}\n{err}")
        return

    results = report["results"]
    total = len(results)
    passed_cnt = sum(1 for r in results if r["passed"])
    all_ok = report["passed"]
    warn_text = report.get("warnings", "").strip()
    missing_syms = report.get("missing_symbols", [])

    border_col = "#2e8b57" if all_ok else "#d9534f"
    bg_col = "rgba(46,139,87,0.12)" if all_ok else "rgba(217,83,79,0.12)"
    badge = "✅ 全部通过" if all_ok else "❌ 未全部通过"
    warn_badge = f" | {lang_label} 零警告" if not warn_text else f" | ⚠️ {lang_label} 有编译警告"

    parts = [
        f"<div style='padding:10px 14px;border-left:4px solid {border_col};background:{bg_col};border-radius:4px;margin-bottom:8px;'>",
        f"<strong>{badge} ({passed_cnt}/{total}) — {html.escape(header_title)}{warn_badge}</strong>",
        "</div>",
    ]

    if warn_text:
        parts.append(
            "<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
            f"<strong>⚠️ 编译警告（建议清零）：</strong>{_fmt_pre(warn_text, 2000)}</div>"
        )

    if missing_syms:
        syms_str = ", ".join(f"<code>{html.escape(s)}</code>" for s in missing_syms)
        parts.append(
            "<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
            f"<strong>💡 规范提醒：</strong>题目要求实现符号 {syms_str}，当前代码中未检测到。</div>"
        )

    rows = []
    for r in results:
        icon = "✅" if r["passed"] else "❌"
        rows.append(
            "<tr>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>{r['index']}</td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(r['name'])}</td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'><strong>{icon} {html.escape(r['status'])}</strong></td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);text-align:right;'>{r['elapsed_ms']:.1f} ms</td>"
            "</tr>"
        )

    parts.append(
        "<table style='border-collapse:collapse;font-size:13px;margin-bottom:8px;'>"
        "<thead><tr>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>#</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>测试点</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>结果</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>耗时</th>"
        "</tr></thead><tbody>" + "".join(rows) + "</tbody></table>"
    )

    for r in results:
        if not r["passed"]:
            detail = [
                "<details open style='margin:6px 0;padding:8px 10px;border:1px solid rgba(217,83,79,0.4);border-radius:4px;'>",
                f"<summary><strong>❌ 用例 {r['index']}（{html.escape(r['name'])}）— {html.escape(r['status'])}</strong></summary>",
                f"<div style='margin-top:6px;'><strong>输入：</strong>{_fmt_pre(r['in'])}</div>",
                f"<div><strong>期望输出：</strong>{_fmt_pre(r['expected'])}</div>",
                f"<div><strong>你的输出：</strong>{_fmt_pre(r['actual'])}</div>",
            ]
            if r["stderr"]:
                detail.append(f"<div><strong>标准错误：</strong>{_fmt_pre(r['stderr'])}</div>")
            detail.append("</details>")
            parts.append("".join(detail))

    plain_lines = [f"{badge} ({passed_cnt}/{total}) - {header_title} [{lang_label}]"]
    if warn_text:
        plain_lines.append("Warnings:\n" + warn_text)
    for r in results:
        plain_lines.append(f"  [{r['status']}] #{r['index']} {r['name']} ({r['elapsed_ms']:.1f} ms)")
    _display_html("".join(parts), "\n".join(plain_lines))


def _render_custom_run(source_code: str, stdin_text: str, lang: str = "cpp") -> None:
    lang_label = "C11" if lang == "c" else "C++17"
    with tempfile.TemporaryDirectory(prefix="dsajudge_custom_") as build_dir:
        ok, exe_path, diag = compile_source(source_code, build_dir, lang=lang)
        if not ok:
            _display_html(
                "<div style='padding:10px 14px;border-left:4px solid #d9534f;background:rgba(217,83,79,0.12);border-radius:4px;'>"
                f"<strong>❌ 编译失败（{lang_label}）</strong>{_fmt_pre(diag, 3000)}</div>",
                f"[CE/{lang_label}]\n{diag}",
            )
            return

        res = run_exe(exe_path, stdin_text=stdin_text)
        parts = []
        if diag.strip():
            parts.append(
                "<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
                f"<strong>⚠️ 编译警告：</strong>{_fmt_pre(diag, 2000)}</div>"
            )
        status_label = (
            "⏱️ 运行超时"
            if res["timeout"]
            else f"✅ 运行完成（{lang_label}，退出码 {res['returncode']}，耗时 {res['elapsed_ms']:.1f} ms）"
        )
        bcol = "#d9534f" if (res["timeout"] or res["returncode"] != 0) else "#3b82f6"
        parts.append(
            f"<div style='padding:10px 14px;border-left:4px solid {bcol};background:rgba(59,130,246,0.10);border-radius:4px;'>"
            f"<strong>{status_label}</strong>"
            f"<div style='margin-top:6px;'><strong>自定义输入：</strong>{_fmt_pre(stdin_text)}</div>"
            f"<div><strong>程序输出：</strong>{_fmt_pre(res['stdout'])}</div>"
            + (f"<div><strong>标准错误：</strong>{_fmt_pre(res['stderr'])}</div>" if res["stderr"] else "")
            + "</div>"
        )
        _display_html("".join(parts), f"{status_label}\nOUT:\n{res['stdout']}")


def _parse_magic_line(line: str) -> Tuple[Optional[str], Optional[str], bool]:
    tokens = shlex.split(line) if line.strip() else []
    qid: Optional[str] = None
    custom_stdin: Optional[str] = None
    strict_ws = False
    i = 0
    while i < len(tokens):
        tok = tokens[i]
        if tok == "--stdin" and i + 1 < len(tokens):
            custom_stdin = tokens[i + 1].replace("\\n", "\n").replace("\\t", "\t")
            i += 2
        elif tok == "--strict-ws":
            strict_ws = True
            i += 1
        elif not tok.startswith("-"):
            qid = tok
            i += 1
        else:
            i += 1
    return qid, custom_stdin, strict_ws


def _make_cell_magic(lang: str):
    def _magic(line: str, cell: str) -> None:
        qid, custom_stdin, strict_ws = _parse_magic_line(line)
        if custom_stdin is not None or qid is None:
            _render_custom_run(cell, custom_stdin or "", lang=lang)
            return
        report = judge_code(qid, cell, lang=lang, strict_ws=strict_ws, record=True)
        _render_judge_report(report)

    return _magic


def check_env() -> None:
    register_magics()
    gpp = _find_compiler("cpp")
    gpp_ver = subprocess.run([gpp, "--version"], capture_output=True, creationflags=_creation_flags()).stdout.decode("utf-8", errors="replace").splitlines()[0]
    cases_db = load_all_cases(force_reload=True)
    total_cases = sum(len(v.get("cases", [])) for v in cases_db.values())
    func_cnt = sum(1 for v in cases_db.values() if v.get("mode") == "function")
    html_out = (
        "<div style='padding:10px 14px;border-left:4px solid #2e8b57;background:rgba(46,139,87,0.12);border-radius:4px;'>"
        "<strong>✅ ZJU DSA 刷题判题环境已就绪（C++17）</strong><br>"
        f"• C++ 编译器：<code>{html.escape(gpp)}</code>（{html.escape(gpp_ver)}）<br>"
        f"• 编译参数：<code>{' '.join(CPP_FLAGS)}</code><br>"
        f"• 已加载题库：<strong>{len(cases_db)}</strong> 题（含 <strong>{func_cnt}</strong> 道函数题）、共 <strong>{total_cases}</strong> 组测试用例<br>"
        "• 魔法指令：<code>%%cpp Q01_01</code> / <code>%%cpp Q01_03</code> / <code>%%cpp --stdin \"...\"</code>"
        "</div>"
    )
    _display_html(html_out, f"OK: {gpp} ({gpp_ver}), {len(cases_db)} problems, {total_cases} cases.")


def show_cases(qid: str) -> None:
    cases_db = load_all_cases()
    if qid not in cases_db:
        print(f"未找到题号 {qid}")
        return
    meta = cases_db[qid]
    mode_tag = "函数题" if meta.get("mode") == "function" else "编程题"
    parts = [f"<div><strong>📋 {html.escape(qid)} {html.escape(meta.get('title', ''))}（{mode_tag}）测试样例</strong>"]
    for idx, tc in enumerate(meta.get("cases", []), 1):
        gen = tc.get("gen")
        if gen:
            parts.append(
                "<div style='margin:6px 0;padding:6px 10px;border:1px solid rgba(127,127,127,0.3);border-radius:4px;'>"
                f"<strong>用例 {idx}（{html.escape(tc.get('name', ''))}）</strong>"
                f"<div><em>自动生成大规模性能/压力用例：{html.escape(json.dumps(gen, ensure_ascii=False))}</em></div>"
                "</div>"
            )
        else:
            parts.append(
                "<div style='margin:6px 0;padding:6px 10px;border:1px solid rgba(127,127,127,0.3);border-radius:4px;'>"
                f"<strong>用例 {idx}（{html.escape(tc.get('name', ''))}）</strong>"
                f"<div>输入：{_fmt_pre(tc.get('in', ''))}</div>"
                f"<div>期望输出：{_fmt_pre(tc.get('out', ''))}</div>"
                "</div>"
            )
    parts.append("</div>")
    _display_html("".join(parts), f"{qid}: {len(meta.get('cases', []))} cases")


def list_problems(chapter: Optional[str] = None) -> None:
    cases_db = load_all_cases()
    prog: Dict[str, Any] = {}
    if PROGRESS_FILE.is_file():
        prog = json.loads(PROGRESS_FILE.read_text(encoding="utf-8"))
    rows = []
    for qid in sorted(cases_db.keys()):
        meta = cases_db[qid]
        ch = meta.get("chapter", "")
        if chapter and chapter not in ch:
            continue
        passed = prog.get(qid, {}).get("passed", False)
        status = "✅" if passed else "⬜"
        mode = "函数题" if meta.get("mode") == "function" else "编程题"
        rows.append(
            "<tr>"
            f"<td style='padding:3px 8px;border:1px solid rgba(127,127,127,0.25);text-align:center;'>{status}</td>"
            f"<td style='padding:3px 8px;border:1px solid rgba(127,127,127,0.25);'><code>{html.escape(qid)}</code></td>"
            f"<td style='padding:3px 8px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(ch)}</td>"
            f"<td style='padding:3px 8px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(meta.get('title', ''))}</td>"
            f"<td style='padding:3px 8px;border:1px solid rgba(127,127,127,0.25);'>{mode}</td>"
            "</tr>"
        )
    html_out = (
        "<table style='border-collapse:collapse;font-size:13px;'>"
        "<thead><tr>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>状态</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>题号</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>章节</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>题目</th>"
        "<th style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>题型</th>"
        "</tr></thead><tbody>" + "".join(rows) + "</tbody></table>"
    )
    _display_html(html_out, f"Total listed: {len(rows)}")


def progress() -> None:
    cases_db = load_all_cases()
    prog: Dict[str, Any] = {}
    if PROGRESS_FILE.is_file():
        prog = json.loads(PROGRESS_FILE.read_text(encoding="utf-8"))

    by_ch: Dict[str, List[str]] = {}
    for qid in sorted(cases_db.keys()):
        ch = cases_db[qid].get("chapter", qid[:3])
        by_ch.setdefault(ch, []).append(qid)

    rows = []
    tot_all = 0
    tot_pass = 0
    for ch, qids in by_ch.items():
        p_cnt = sum(1 for q in qids if prog.get(q, {}).get("passed"))
        tot_all += len(qids)
        tot_pass += p_cnt
        pct = (p_cnt / len(qids) * 100.0) if qids else 0.0
        rows.append(
            "<tr>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(ch)}</td>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);text-align:center;'>{p_cnt} / {len(qids)}</td>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);text-align:right;'>{pct:.1f}%</td>"
            "</tr>"
        )

    tot_pct = (tot_pass / tot_all * 100.0) if tot_all else 0.0
    html_out = (
        f"<div><strong>📊 ZJU DSA 刷题总进度：{tot_pass} / {tot_all}（{tot_pct:.1f}%）</strong>"
        "<table style='border-collapse:collapse;font-size:13px;margin-top:6px;'>"
        "<thead><tr>"
        "<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>章节</th>"
        "<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>已通过 / 题数</th>"
        "<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>完成率</th>"
        f"</tr></thead><tbody>{''.join(rows)}</tbody></table></div>"
    )
    _display_html(html_out, f"Total progress: {tot_pass}/{tot_all} ({tot_pct:.1f}%)")


def reset_progress() -> None:
    if PROGRESS_FILE.is_file():
        PROGRESS_FILE.unlink()
    print("已清空本地刷题进度记录。")


def register_magics() -> None:
    try:
        from IPython import get_ipython

        ip = get_ipython()
        if ip is not None:
            ip.register_magic_function(_make_cell_magic("cpp"), magic_kind="cell", magic_name="cpp")
            ip.register_magic_function(_make_cell_magic("c"), magic_kind="cell", magic_name="c")
    except Exception:
        pass


register_magics()
