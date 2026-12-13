# -*- coding: utf-8 -*-
"""
VS Code Jupyter C89 刷题编译运行与自动判题引擎
------------------------------------------------
用法（在每个章节 Notebook 顶部运行一次初始化代码格即可）：
    import c_judge

之后在任意代码格首行写魔法指令：
    %%c Q03_01                  # 严格 C89 编译并自动跑该题全部测试用例
    %%c --stdin "3 4 5"         # 严格 C89 编译并用自定义输入运行一次（支持 \\n 换行）
    %%c                         # 严格 C89 编译并直接运行（无输入）

常用辅助函数：
    c_judge.check_env()         # 检查 gcc 与严格 C89 编译环境
    c_judge.show_cases('Q03_01')# 查看某题的测试样例
    c_judge.progress()          # 查看各章节刷题通过进度
    c_judge.reset_progress()    # 清空本地刷题进度记录
"""

from __future__ import annotations

import html
import json
import os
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

DEFAULT_GCC_CANDIDATES = [
    r"C:\msys64\ucrt64\bin\gcc.exe",
    r"C:\msys64\mingw64\bin\gcc.exe",
]

STRICT_C89_FLAGS = [
    "-std=c89",
    "-pedantic-errors",
    "-Wall",
    "-Wextra",
    "-fdiagnostics-color=never",
]

_CASES_CACHE: Optional[Dict[str, Dict[str, Any]]] = None


def find_gcc() -> str:
    for cand in DEFAULT_GCC_CANDIDATES:
        if os.path.isfile(cand):
            return cand
    found = shutil.which("gcc")
    if found:
        return found
    raise FileNotFoundError(
        "未找到 gcc 编译器！请确认 C:\\msys64\\ucrt64\\bin\\gcc.exe 存在或已将 gcc 加入系统 PATH。"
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


def compile_c(source_code: str, work_dir: str, extra_flags: Optional[List[str]] = None) -> Tuple[bool, str, str]:
    """Compile C89 code in work_dir. Returns (ok, exe_path, compiler_output)."""
    gcc = find_gcc()
    src_path = os.path.join(work_dir, "main.c")
    exe_path = os.path.join(work_dir, "main.exe" if os.name == "nt" else "main")
    with open(src_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(source_code)
        if not source_code.endswith("\n"):
            f.write("\n")

    cmd = [gcc] + list(STRICT_C89_FLAGS)
    if extra_flags:
        cmd.extend(extra_flags)
    cmd.extend([src_path, "-o", exe_path, "-lm"])

    proc = subprocess.run(
        cmd,
        cwd=work_dir,
        capture_output=True,
        creationflags=_creation_flags(),
    )
    stderr = proc.stderr.decode("utf-8", errors="replace").strip()
    stdout = proc.stdout.decode("utf-8", errors="replace").strip()
    diag = "\n".join(x for x in (stdout, stderr) if x)
    # Strip temp directory prefix so line numbers are clean and readable
    diag = diag.replace(src_path, "main.c")
    return proc.returncode == 0, exe_path, diag


def run_exe(
    exe_path: str,
    stdin_text: str = "",
    timeout_sec: float = 3.0,
    files_in: Optional[Dict[str, str]] = None,
    files_out_names: Optional[List[str]] = None,
) -> Dict[str, Any]:
    """Run compiled executable in an isolated per-case temp dir."""
    with tempfile.TemporaryDirectory(prefix="cjudge_run_") as run_dir:
        if files_in:
            for fname, content in files_in.items():
                fpath = Path(run_dir) / fname
                fpath.parent.mkdir(parents=True, exist_ok=True)
                fpath.write_text(content, encoding="utf-8", newline="\n")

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
            stdout = proc.stdout.decode("utf-8", errors="replace")
            stderr = proc.stderr.decode("utf-8", errors="replace")
            files_out: Dict[str, Optional[str]] = {}
            if files_out_names:
                for fname in files_out_names:
                    fpath = Path(run_dir) / fname
                    files_out[fname] = fpath.read_text(encoding="utf-8", errors="replace") if fpath.is_file() else None
            return {
                "timeout": False,
                "returncode": proc.returncode,
                "stdout": stdout,
                "stderr": stderr,
                "elapsed_ms": elapsed_ms,
                "files_out": files_out,
            }
        except subprocess.TimeoutExpired:
            elapsed_ms = (time.perf_counter() - t0) * 1000.0
            return {
                "timeout": True,
                "returncode": -1,
                "stdout": "",
                "stderr": f"运行超时（超过 {timeout_sec:.1f} 秒，请检查是否存在死循环或等待多余输入）",
                "elapsed_ms": elapsed_ms,
                "files_out": {},
            }


def _check_required_symbols(source_code: str, required_symbols: List[str]) -> List[str]:
    if not required_symbols:
        return []
    # Strip C comments before symbol check
    no_comments = re.sub(r"/\*.*?\*/", " ", source_code, flags=re.DOTALL)
    missing = []
    for sym in required_symbols:
        if not re.search(r"\b" + re.escape(sym) + r"\b", no_comments):
            missing.append(sym)
    return missing


def _record_progress(qid: str, passed: bool, warnings_count: int) -> None:
    try:
        data = {}
        if PROGRESS_FILE.is_file():
            data = json.loads(PROGRESS_FILE.read_text(encoding="utf-8"))
        prev = data.get(qid, {})
        data[qid] = {
            "passed": bool(passed or prev.get("passed", False)),
            "last_passed": bool(passed),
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
    strict_ws: bool = False,
    record: bool = True,
    timeout_sec: float = 3.0,
) -> Dict[str, Any]:
    """Compile and evaluate source_code against all test cases for qid."""
    cases_db = load_all_cases()
    if qid not in cases_db:
        return {
            "qid": qid,
            "error": f"未找到题号 '{qid}' 的测试集，请检查题号拼写。",
            "compiled": False,
            "passed": False,
            "warnings": "",
            "results": [],
        }

    meta = cases_db[qid]
    test_cases = meta.get("cases", [])
    float_tol = meta.get("float_tol")
    req_syms = meta.get("required_symbols", [])
    missing_syms = _check_required_symbols(source_code, req_syms)

    with tempfile.TemporaryDirectory(prefix="cjudge_build_") as build_dir:
        ok, exe_path, diag = compile_c(source_code, build_dir)
        if not ok:
            if record:
                _record_progress(qid, False, 1)
            return {
                "qid": qid,
                "title": meta.get("title", ""),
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
            stdin_text = tc.get("in", "")
            expected_out = tc.get("out", "")
            files_in = tc.get("files_in")
            expected_files = tc.get("files_out")
            tc_timeout = float(tc.get("timeout", timeout_sec))

            run_res = run_exe(
                exe_path,
                stdin_text=stdin_text,
                timeout_sec=tc_timeout,
                files_in=files_in,
                files_out_names=list(expected_files.keys()) if expected_files else None,
            )

            file_mismatches = []
            if expected_files and not run_res["timeout"] and run_res["returncode"] == 0:
                for fname, exp_fcontent in expected_files.items():
                    act_fcontent = run_res["files_out"].get(fname)
                    if act_fcontent is None:
                        file_mismatches.append((fname, exp_fcontent, "<未生成该文件>"))
                    elif not _outputs_match(exp_fcontent, act_fcontent, strict_ws=strict_ws, float_tol=float_tol):
                        file_mismatches.append((fname, exp_fcontent, act_fcontent))

            stdout_ok = _outputs_match(expected_out, run_res["stdout"], strict_ws=strict_ws, float_tol=float_tol)
            case_ok = (
                (not run_res["timeout"])
                and run_res["returncode"] == 0
                and stdout_ok
                and (len(file_mismatches) == 0)
            )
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
                    "in": stdin_text,
                    "expected": expected_out,
                    "actual": run_res["stdout"],
                    "stderr": run_res["stderr"],
                    "elapsed_ms": run_res["elapsed_ms"],
                    "file_mismatches": file_mismatches,
                    "files_in": files_in or {},
                }
            )

        warnings_count = 1 if diag.strip() else 0
        if record:
            _record_progress(qid, all_pass, warnings_count)

        return {
            "qid": qid,
            "title": meta.get("title", ""),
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


def _fmt_pre(text: str, max_len: int = 1200) -> str:
    if text == "":
        return "<em>(空)</em>"
    shown = text if len(text) <= max_len else text[:max_len] + f"\n... (已截断，共 {len(text)} 字符)"
    return f"<pre style='margin:4px 0;padding:6px 8px;border-radius:4px;background:rgba(127,127,127,0.12);white-space:pre-wrap;font-family:Consolas,monospace;font-size:12px;'>{html.escape(shown)}</pre>"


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
    header_title = f"{qid} {title}".strip()

    if not report["compiled"]:
        err = report["compile_error"]
        html_out = (
            f"<div style='padding:10px 14px;border-left:4px solid #d9534f;background:rgba(217,83,79,0.12);border-radius:4px;'>"
            f"<strong>❌ 编译失败（严格 C89）— {html.escape(header_title)}</strong>"
            f"{_fmt_pre(err, 3000)}"
            f"<div style='font-size:12px;opacity:0.85;margin-top:4px;'>提示：严格 C89 要求所有变量在代码块开头声明、不能使用 <code>//</code> 单行注释、<code>printf</code> 输出 <code>double</code> 用 <code>%f</code>（<code>scanf</code> 用 <code>%lf</code>）。</div>"
            f"</div>"
        )
        _display_html(html_out, f"[CE] {header_title}\n{err}")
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
    warn_badge = " | 严格 C89 零警告" if not warn_text else " | ⚠️ 有编译警告"

    parts = [
        f"<div style='padding:10px 14px;border-left:4px solid {border_col};background:{bg_col};border-radius:4px;margin-bottom:8px;'>",
        f"<strong>{badge} ({passed_cnt}/{total}) — {html.escape(header_title)}{warn_badge}</strong>",
        "</div>",
    ]

    if warn_text:
        parts.append(
            f"<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
            f"<strong>⚠️ 编译警告（建议清零）：</strong>{_fmt_pre(warn_text, 2000)}</div>"
        )

    if missing_syms:
        syms_str = ", ".join(f"<code>{html.escape(s)}</code>" for s in missing_syms)
        parts.append(
            f"<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
            f"<strong>💡 规范提醒：</strong>题目要求定义或使用符号 {syms_str}，当前代码中未检测到（测试用例虽已运行，但机考可能要求按指定原型编写）。</div>"
        )

    rows = []
    for r in results:
        icon = "✅" if r["passed"] else "❌"
        rows.append(
            f"<tr>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>{r['index']}</td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(r['name'])}</td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);'><strong>{icon} {html.escape(r['status'])}</strong></td>"
            f"<td style='padding:4px 8px;border:1px solid rgba(127,127,127,0.25);text-align:right;'>{r['elapsed_ms']:.1f} ms</td>"
            f"</tr>"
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
                f"<details open style='margin:6px 0;padding:8px 10px;border:1px solid rgba(217,83,79,0.4);border-radius:4px;'>",
                f"<summary><strong>❌ 用例 {r['index']}（{html.escape(r['name'])}）— {html.escape(r['status'])}</strong></summary>",
                f"<div style='margin-top:6px;'><strong>输入：</strong>{_fmt_pre(r['in'])}</div>",
                f"<div><strong>期望输出：</strong>{_fmt_pre(r['expected'])}</div>",
                f"<div><strong>你的输出：</strong>{_fmt_pre(r['actual'])}</div>",
            ]
            if r["stderr"]:
                detail.append(f"<div><strong>标准错误：</strong>{_fmt_pre(r['stderr'])}</div>")
            for fname, exp_fc, act_fc in r.get("file_mismatches", []):
                detail.append(
                    f"<div><strong>文件 <code>{html.escape(fname)}</code> 期望内容：</strong>{_fmt_pre(exp_fc)}</div>"
                    f"<div><strong>文件 <code>{html.escape(fname)}</code> 实际内容：</strong>{_fmt_pre(act_fc)}</div>"
                )
            detail.append("</details>")
            parts.append("".join(detail))

    plain_lines = [f"{badge} ({passed_cnt}/{total}) - {header_title}"]
    if warn_text:
        plain_lines.append("Warnings:\n" + warn_text)
    for r in results:
        plain_lines.append(f"  [{r['status']}] #{r['index']} {r['name']} ({r['elapsed_ms']:.1f} ms)")
    _display_html("".join(parts), "\n".join(plain_lines))


def _render_custom_run(source_code: str, stdin_text: str) -> None:
    with tempfile.TemporaryDirectory(prefix="cjudge_custom_") as build_dir:
        ok, exe_path, diag = compile_c(source_code, build_dir)
        if not ok:
            _display_html(
                f"<div style='padding:10px 14px;border-left:4px solid #d9534f;background:rgba(217,83,79,0.12);border-radius:4px;'>"
                f"<strong>❌ 编译失败（严格 C89）</strong>{_fmt_pre(diag, 3000)}</div>",
                f"[CE]\n{diag}",
            )
            return

        res = run_exe(exe_path, stdin_text=stdin_text)
        parts = []
        if diag.strip():
            parts.append(
                f"<div style='padding:8px 12px;border-left:4px solid #e6a23c;background:rgba(230,162,60,0.12);border-radius:4px;margin-bottom:8px;'>"
                f"<strong>⚠️ 编译警告：</strong>{_fmt_pre(diag, 2000)}</div>"
            )
        status_label = (
            "⏱️ 运行超时"
            if res["timeout"]
            else (f"✅ 运行完成（退出码 {res['returncode']}，耗时 {res['elapsed_ms']:.1f} ms）")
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
    """Parse %%c arguments. Returns (qid, custom_stdin, strict_ws)."""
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


def c_cell_magic(line: str, cell: str) -> None:
    qid, custom_stdin, strict_ws = _parse_magic_line(line)
    if custom_stdin is not None or qid is None:
        _render_custom_run(cell, custom_stdin or "")
        return
    report = judge_code(qid, cell, strict_ws=strict_ws, record=True)
    _render_judge_report(report)


def check_env() -> None:
    gcc = find_gcc()
    proc = subprocess.run([gcc, "--version"], capture_output=True, creationflags=_creation_flags())
    ver = proc.stdout.decode("utf-8", errors="replace").splitlines()[0] if proc.stdout else "unknown"
    cases_db = load_all_cases(force_reload=True)
    html_out = (
        f"<div style='padding:10px 14px;border-left:4px solid #2e8b57;background:rgba(46,139,87,0.12);border-radius:4px;'>"
        f"<strong>✅ 严格 C89 刷题环境已就绪</strong><br>"
        f"• 编译器：<code>{html.escape(gcc)}</code>（{html.escape(ver)}）<br>"
        f"• 编译参数：<code>{' '.join(STRICT_C89_FLAGS)} -lm</code><br>"
        f"• 已加载测试题库：<strong>{len(cases_db)}</strong> 题（可直接用 <code>%%c 题号</code> 自动判题，或 <code>%%c --stdin \"...\"</code> 自由调试）"
        f"</div>"
    )
    _display_html(html_out, f"OK: {gcc} ({ver}), {len(cases_db)} problems loaded.")


def show_cases(qid: str) -> None:
    cases_db = load_all_cases()
    if qid not in cases_db:
        print(f"未找到题号 {qid}")
        return
    meta = cases_db[qid]
    parts = [f"<div><strong>📋 {html.escape(qid)} {html.escape(meta.get('title', ''))} 测试样例</strong>"]
    for idx, tc in enumerate(meta.get("cases", []), 1):
        parts.append(
            f"<div style='margin:6px 0;padding:6px 10px;border:1px solid rgba(127,127,127,0.3);border-radius:4px;'>"
            f"<strong>用例 {idx}（{html.escape(tc.get('name', ''))}）</strong>"
            f"<div>输入：{_fmt_pre(tc.get('in', ''))}</div>"
            f"<div>期望输出：{_fmt_pre(tc.get('out', ''))}</div>"
            f"</div>"
        )
    parts.append("</div>")
    _display_html("".join(parts), f"{qid}: {len(meta.get('cases', []))} cases")


def progress() -> None:
    cases_db = load_all_cases()
    prog = {}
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
            f"<tr>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>{html.escape(ch)}</td>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);text-align:center;'>{p_cnt} / {len(qids)}</td>"
            f"<td style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);text-align:right;'>{pct:.1f}%</td>"
            f"</tr>"
        )

    tot_pct = (tot_pass / tot_all * 100.0) if tot_all else 0.0
    html_out = (
        f"<div><strong>📊 刷题总进度：{tot_pass} / {tot_all}（{tot_pct:.1f}%）</strong>"
        f"<table style='border-collapse:collapse;font-size:13px;margin-top:6px;'>"
        f"<thead><tr>"
        f"<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>章节</th>"
        f"<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>已通过 / 题数</th>"
        f"<th style='padding:4px 10px;border:1px solid rgba(127,127,127,0.25);'>完成率</th>"
        f"</tr></thead><tbody>{''.join(rows)}</tbody></table></div>"
    )
    _display_html(html_out, f"Total progress: {tot_pass}/{tot_all} ({tot_pct:.1f}%)")


def reset_progress() -> None:
    if PROGRESS_FILE.is_file():
        PROGRESS_FILE.unlink()
    print("已清空本地刷题进度记录。")


def register_magic() -> None:
    try:
        from IPython import get_ipython

        ip = get_ipython()
        if ip is not None:
            ip.register_magic_function(c_cell_magic, magic_kind="cell", magic_name="c")
    except Exception:
        pass


register_magic()
