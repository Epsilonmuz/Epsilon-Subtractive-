# Builds docs/manual.html (styled, printable to PDF) from README.md
import markdown, re, pathlib
root = pathlib.Path(__file__).resolve().parent.parent
md = (root / "README.md").read_text(encoding="utf-8")
md = md.replace("docs/img/", "img/")
body = markdown.markdown(md, extensions=["tables", "md_in_html"])
html = f"""<!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>EPSILON Subtractive — Manual</title>
<style>
:root{{--bg:#14161c;--panel:#1c1f27;--hair:#2e3340;--text:#eceae4;--dim:#9aa0ad;--champ:#d8c08c}}
body{{margin:0;background:var(--bg);color:var(--text);font:16px/1.6 -apple-system,BlinkMacSystemFont,Inter,Segoe UI,Roboto,sans-serif}}
main{{max-width:980px;margin:0 auto;padding:28px 20px 60px}}
h1{{font-weight:300;letter-spacing:.14em;font-size:38px;margin:.2em 0}}
h2{{color:var(--champ);letter-spacing:.06em;border-bottom:1px solid var(--hair);padding-bottom:6px;margin-top:2.2em}}
h3{{font-weight:500;color:var(--dim)}}
a{{color:var(--champ)}}
img{{max-width:100%;border-radius:12px;border:1px solid var(--hair)}}
table{{border-collapse:collapse;width:100%;margin:14px 0;font-size:14.5px;background:var(--panel);border-radius:12px;overflow:hidden}}
th,td{{padding:9px 12px;border-bottom:1px solid var(--hair);text-align:left;vertical-align:top}}
th{{background:#252935;color:var(--champ);font-size:12px;letter-spacing:.08em;text-transform:uppercase}}
blockquote{{margin:16px 0;padding:14px 18px;background:linear-gradient(90deg,rgba(216,192,140,.16),transparent);border-left:3px solid var(--champ);border-radius:8px}}
code{{background:#252935;padding:2px 6px;border-radius:5px;font-size:.9em}}
hr{{border:none;border-top:1px solid var(--hair);margin:30px 0}}
@media print{{body{{background:#fff;color:#111}} table{{background:#fafafa}} th{{background:#eee;color:#5a4a20}} h2{{color:#7a6230}} img{{border-color:#ccc}} a{{color:#7a6230}} h2{{page-break-after:avoid}} img,table{{page-break-inside:avoid}}}}
</style></head><body><main>{body}</main></body></html>"""
(root / "docs" / "manual.html").write_text(html, encoding="utf-8")
print("wrote docs/manual.html")

# Stand-alone copy for the download packages: pictures embedded, opens offline with a double-click
import base64, sys
out = sys.argv[1] if len(sys.argv) > 1 else None
if out:
    def embed(m):
        f = root / "docs" / m.group(1)
        return 'src="data:image/png;base64,' + base64.b64encode(f.read_bytes()).decode() + '"'
    solo = re.sub(r'src="(img/[^"]+\.png)"', embed, html)
    pathlib.Path(out).write_text(solo, encoding="utf-8")
    print("wrote", out)
