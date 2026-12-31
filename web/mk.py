"""docs/try/index.html: the browser version, a page with its font, the shared FM-1 (shell.js) and the instrument inside, one file (run by make)."""
import base64, pathlib
W = pathlib.Path(__file__).parent; b = lambda f: base64.b64encode(f.read_bytes()).decode()
sh = (W / 'shell.js').read_text().replace('export const ', 'const ').replace('export function ', 'function ')
page = (W / 'page.html').read_text().replace('@@FONT@@', b(W / 'tm.woff')).replace('@@WASM@@', b(W.parent / 'build/unari.wasm')).replace('@@MARK@@', b(W / 'mark.png')).replace('@@MARKDAY@@', b(W / 'mark-day.png')).replace('@@SHELL@@', sh)
D = W.parent / 'docs'; (D / 'try').mkdir(parents=True, exist_ok=True); (D / 'try' / 'index.html').write_text(page)
