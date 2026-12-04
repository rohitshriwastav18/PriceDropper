<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>PriceDropper – Smart Discount Calculator</title>
  <meta name="description" content="Calculate discounted prices, savings and tax instantly.">
  <style>
:root{
  --bg:#f3f6f4; --card:#fff; --ink:#14231f; --muted:#5b6b66; --line:#d9e2de;
  --brand:#0f6b57; --brand-ink:#fff; --accent:#e8590c; --err:#c92a2a; --soft:#e6f2ee;
  --radius:14px; font-family:"Segoe UI",system-ui,-apple-system,Roboto,sans-serif;
}
:root[data-theme="dark"]{
  --bg:#0e1714; --card:#16221e; --ink:#e8f1ee; --muted:#9db0a9; --line:#2a3b36;
  --brand:#3ec9a3; --brand-ink:#06201a; --accent:#ff8a4c; --err:#ff7b7b; --soft:#1d2f29;
}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);line-height:1.5}
.app{max-width:960px;margin:0 auto;padding:24px 16px 40px}
.brand{position:relative;margin-bottom:20px}
.brand h1{margin:0;font-size:2rem;letter-spacing:-.02em;color:var(--brand)}
.brand p{margin:2px 0 0;color:var(--muted)}
.icon-btn{position:absolute;right:0;top:0;width:42px;height:42px;border-radius:50%;border:1px solid var(--line);background:var(--card);color:var(--ink);font-size:1.2rem;cursor:pointer}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}
.card{background:var(--card);border:1px solid var(--line);border-radius:var(--radius);padding:22px}
.card h2{margin:0 0 16px;font-size:1.1rem}
.field{margin-bottom:16px;flex:1}
label{display:block;font-weight:600;font-size:.9rem;margin-bottom:6px}
input,select{width:100%;padding:12px;font:inherit;color:var(--ink);background:var(--bg);border:1.5px solid var(--line);border-radius:10px}
.input-wrap{position:relative}
.input-wrap .affix{position:absolute;left:12px;top:50%;transform:translateY(-50%);color:var(--muted);pointer-events:none}
.input-wrap .affix.end{left:auto;right:12px}
.input-wrap input{padding-left:34px}
.input-wrap .affix.end ~ *{}
#discount,#tax{padding-left:12px;padding-right:34px}
input.invalid{border-color:var(--err)}
:focus-visible{outline:3px solid var(--accent);outline-offset:2px}
.err{display:block;min-height:1.1em;color:var(--err);font-size:.8rem;margin-top:4px}
.row{display:flex;gap:12px}
.chips{display:flex;flex-wrap:wrap;gap:8px;margin-top:6px}
.chips button{padding:6px 12px;border-radius:999px;border:1px solid var(--line);background:var(--soft);color:var(--ink);cursor:pointer;font:inherit;font-size:.85rem}
.chips button:hover{border-color:var(--brand)}
.actions{display:flex;gap:10px}
.btn{padding:12px 18px;border-radius:10px;border:1.5px solid var(--line);background:var(--card);color:var(--ink);font:inherit;font-weight:600;cursor:pointer}
.btn.primary{background:var(--brand);color:var(--brand-ink);border-color:var(--brand);flex:1}
.btn.small{padding:6px 12px;font-size:.85rem}
.btn:disabled{opacity:.5;cursor:not-allowed}
.result{display:flex;flex-direction:column}
.final{font-size:2.6rem;font-weight:800;margin:0;color:var(--brand);letter-spacing:-.02em;word-break:break-word}
.sub{margin:4px 0 14px;color:var(--muted)}
.bar{height:10px;background:var(--soft);border-radius:99px;overflow:hidden;margin-bottom:16px}
.bar span{display:block;height:100%;width:0;background:var(--accent);transition:width .4s}
.breakdown{margin:0 0 16px}
.breakdown div{display:flex;justify-content:space-between;padding:9px 0;border-bottom:1px dashed var(--line)}
.breakdown dt{color:var(--muted)} .breakdown dd{margin:0;font-weight:600}
.toast{margin-top:8px;font-size:.85rem;color:var(--brand);min-height:1.2em}
.history{margin-top:16px}
.h-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:8px}
.h-head h2{margin:0}
#historyList{list-style:none;margin:0;padding:0}
#historyList li{display:flex;justify-content:space-between;gap:12px;padding:10px 0;border-bottom:1px solid var(--line);font-size:.92rem}
#historyList li:last-child{border:0}
#historyList .empty{color:var(--muted)}
#historyList button{background:none;border:0;color:var(--brand);cursor:pointer;font:inherit;font-weight:600}
footer{text-align:center;color:var(--muted);font-size:.85rem;margin-top:24px}
@media (max-width:720px){.grid{grid-template-columns:1fr}.final{font-size:2.1rem}}
@media (prefers-reduced-motion:reduce){*{transition:none!important}}
</style>
</head>
<body>
  <main class="app">
    <header class="brand">
      <h1>PriceDropper</h1>
      <p>Smart discount calculator</p>
      <button id="themeBtn" class="icon-btn" type="button" aria-label="Toggle dark mode">◐</button>
    </header>

    <div class="grid">
      <section class="card" aria-labelledby="inTitle">
        <h2 id="inTitle">Enter details</h2>
        <form id="calcForm" novalidate>
          <div class="field">
            <label for="price">Original price</label>
            <div class="input-wrap">
              <span id="curSymbol" class="affix">₹</span>
              <input id="price" inputmode="decimal" autocomplete="off" placeholder="0.00" aria-describedby="priceErr">
            </div>
            <small id="priceErr" class="err" role="alert"></small>
          </div>

          <div class="field">
            <label for="discount">Discount percentage</label>
            <div class="input-wrap">
              <input id="discount" inputmode="decimal" autocomplete="off" placeholder="0" aria-describedby="discountErr">
              <span class="affix end">%</span>
            </div>
            <small id="discountErr" class="err" role="alert"></small>
            <div class="chips" aria-label="Quick discounts">
              <button type="button" data-d="5">5%</button><button type="button" data-d="10">10%</button>
              <button type="button" data-d="20">20%</button><button type="button" data-d="30">30%</button>
              <button type="button" data-d="50">50%</button><button type="button" data-d="70">70%</button>
            </div>
          </div>

          <div class="row">
            <div class="field">
              <label for="qty">Quantity</label>
              <input id="qty" inputmode="numeric" autocomplete="off" value="1" aria-describedby="qtyErr">
              <small id="qtyErr" class="err" role="alert"></small>
            </div>
            <div class="field">
              <label for="tax">Tax (optional)</label>
              <div class="input-wrap">
                <input id="tax" inputmode="decimal" autocomplete="off" placeholder="0" aria-describedby="taxErr">
                <span class="affix end">%</span>
              </div>
              <small id="taxErr" class="err" role="alert"></small>
            </div>
          </div>

          <div class="field">
            <label for="currency">Currency</label>
            <select id="currency">
              <option value="INR">INR – Indian Rupee</option>
              <option value="USD">USD – US Dollar</option>
              <option value="EUR">EUR – Euro</option>
              <option value="GBP">GBP – British Pound</option>
              <option value="JPY">JPY – Japanese Yen</option>
            </select>
          </div>

          <div class="actions">
            <button class="btn primary" type="submit">Calculate</button>
            <button class="btn" type="button" id="resetBtn">Reset</button>
          </div>
        </form>
      </section>

      <section class="card result" aria-labelledby="outTitle" aria-live="polite">
        <h2 id="outTitle">Your price</h2>
        <p class="final" id="finalAmt">—</p>
        <p class="sub" id="saveLine">Enter a price and discount to see your savings.</p>
        <div class="bar" aria-hidden="true"><span id="bar"></span></div>
        <dl class="breakdown">
          <div><dt>Original total</dt><dd id="origTotal">—</dd></div>
          <div><dt>Discount amount</dt><dd id="discAmt">—</dd></div>
          <div><dt>Price after discount</dt><dd id="afterDisc">—</dd></div>
          <div><dt>Tax</dt><dd id="taxAmt">—</dd></div>
          <div><dt>Per unit (final)</dt><dd id="perUnit">—</dd></div>
        </dl>
        <button class="btn" type="button" id="copyBtn" disabled>Copy result</button>
        <span id="toast" class="toast" role="status"></span>
      </section>
    </div>

    <section class="card history" aria-labelledby="hTitle">
      <div class="h-head">
        <h2 id="hTitle">Recent calculations</h2>
        <button class="btn small" type="button" id="clearHistory">Clear</button>
      </div>
      <ul id="historyList"></ul>
    </section>

    <footer>PriceDropper · HTML, CSS &amp; JavaScript</footer>
  </main>
  <script>
"use strict";

/* ---------- Helpers ---------- */
const $ = (id) => document.getElementById(id);
const el = {
  price: $("price"), discount: $("discount"), qty: $("qty"), tax: $("tax"),
  currency: $("currency"), symbol: $("curSymbol"), form: $("calcForm"),
  final: $("finalAmt"), saveLine: $("saveLine"), bar: $("bar"),
  orig: $("origTotal"), discAmt: $("discAmt"), after: $("afterDisc"),
  taxAmt: $("taxAmt"), unit: $("perUnit"), copy: $("copyBtn"), toast: $("toast"),
  list: $("historyList"),
};
const HISTORY_KEY = "pricedropper.history";
let lastResult = null;

/* ---------- Validation: numbers only ---------- */
const NUMBER_RE = /^\d*\.?\d*$/;          // digits with optional single decimal point
const INT_RE = /^\d+$/;

function setError(input, msg) {
  $(input.id + "Err").textContent = msg;
  input.classList.toggle("invalid", Boolean(msg));
  input.setAttribute("aria-invalid", msg ? "true" : "false");
}

/** Returns a number, or null (with an error shown) if invalid. */
function readNumber(input, { label, required, max, integer, min = 0 }) {
  const raw = input.value.trim();
  if (raw === "") {
    setError(input, required ? `${label} is required.` : "");
    return required ? null : 0;
  }
  if (integer ? !INT_RE.test(raw) : !NUMBER_RE.test(raw) || raw === ".") {
    setError(input, `${label} must be a number${integer ? " (whole)" : ""}. Letters and symbols are not allowed.`);
    return null;
  }
  const n = Number(raw);
  if (!Number.isFinite(n) || n < min) { setError(input, `${label} must be ${min} or more.`); return null; }
  if (max !== undefined && n > max) { setError(input, `${label} cannot be more than ${max}.`); return null; }
  setError(input, "");
  return n;
}

/** Block non-numeric characters as the user types / pastes. */
function restrictInput(input, allowDecimal) {
  input.addEventListener("input", () => {
    const re = allowDecimal ? /[^\d.]/g : /\D/g;
    let v = input.value.replace(re, "");
    if (allowDecimal) { const [a, ...rest] = v.split("."); v = rest.length ? `${a}.${rest.join("")}` : a; }
    if (v !== input.value) input.value = v;
  });
}

/* ---------- Core calculation (pure functions) ---------- */
function calculateDiscount(price, percent) {
  return round2(price * (percent / 100));
}
function calculateFinal({ price, percent, qty, taxPercent }) {
  const original = round2(price * qty);
  const discount = calculateDiscount(original, percent);
  const afterDiscount = round2(original - discount);
  const tax = round2(afterDiscount * (taxPercent / 100));
  const total = round2(afterDiscount + tax);
  return { original, discount, afterDiscount, tax, total, perUnit: round2(total / qty), percent };
}
const round2 = (n) => Math.round((n + Number.EPSILON) * 100) / 100;

/* ---------- Formatting ---------- */
const LOCALES = { INR: "en-IN", USD: "en-US", EUR: "de-DE", GBP: "en-GB", JPY: "ja-JP" };
function money(n) {
  const c = el.currency.value;
  return new Intl.NumberFormat(LOCALES[c], { style: "currency", currency: c }).format(n);
}
function updateSymbol() {
  const c = el.currency.value;
  el.symbol.textContent = new Intl.NumberFormat(LOCALES[c], { style: "currency", currency: c })
    .formatToParts(0).find((p) => p.type === "currency").value;
}

/* ---------- Render ---------- */
function render(r) {
  el.final.textContent = money(r.total);
  el.saveLine.textContent = r.discount > 0
    ? `You save ${money(r.discount)} (${r.percent}% off)`
    : "No discount applied.";
  el.bar.style.width = `${Math.min(r.percent, 100)}%`;
  el.orig.textContent = money(r.original);
  el.discAmt.textContent = `− ${money(r.discount)}`;
  el.after.textContent = money(r.afterDisc ?? r.afterDiscount);
  el.taxAmt.textContent = `+ ${money(r.tax)}`;
  el.unit.textContent = money(r.perUnit);
  el.copy.disabled = false;
}
function clearResult() {
  ["final", "orig", "discAmt", "after", "taxAmt", "unit"].forEach((k) => (el[k].textContent = "—"));
  el.saveLine.textContent = "Enter a price and discount to see your savings.";
  el.bar.style.width = "0";
  el.copy.disabled = true;
  lastResult = null;
}

function compute(saveToHistory = false) {
  const price = readNumber(el.price, { label: "Price", required: true });
  const percent = readNumber(el.discount, { label: "Discount", required: true, max: 100 });
  const qty = readNumber(el.qty, { label: "Quantity", required: true, integer: true, min: 1 });
  const taxPercent = readNumber(el.tax, { label: "Tax", required: false, max: 100 });
  if ([price, percent, qty, taxPercent].includes(null)) { clearResult(); return; }

  lastResult = { ...calculateFinal({ price, percent, qty, taxPercent }), price, qty, currency: el.currency.value };
  render(lastResult);
  if (saveToHistory) addHistory(lastResult);
}

/* ---------- History (localStorage) ---------- */
function loadHistory() {
  try { return JSON.parse(localStorage.getItem(HISTORY_KEY)) || []; } catch { return []; }
}
function addHistory(r) {
  const h = loadHistory();
  h.unshift({ price: r.price, percent: r.percent, qty: r.qty, tax: r.tax, total: r.total, currency: r.currency });
  try { localStorage.setItem(HISTORY_KEY, JSON.stringify(h.slice(0, 8))); } catch {}
  renderHistory();
}
function renderHistory() {
  const h = loadHistory();
  el.list.innerHTML = "";
  if (!h.length) { el.list.innerHTML = '<li class="empty">No calculations yet.</li>'; return; }
  h.forEach((x, i) => {
    const fmt = (n) => new Intl.NumberFormat(LOCALES[x.currency], { style: "currency", currency: x.currency }).format(n);
    const li = document.createElement("li");
    const text = document.createElement("span");
    text.textContent = `${fmt(x.price)} × ${x.qty}, ${x.percent}% off → ${fmt(x.total)}`;
    const btn = document.createElement("button");
    btn.type = "button"; btn.textContent = "Reuse";
    btn.addEventListener("click", () => {
      el.price.value = x.price; el.discount.value = x.percent; el.qty.value = x.qty;
      el.currency.value = x.currency; updateSymbol(); compute();
    });
    li.append(text, btn); el.list.append(li);
  });
}

/* ---------- Events ---------- */
restrictInput(el.price, true); restrictInput(el.discount, true);
restrictInput(el.tax, true);   restrictInput(el.qty, false);

el.form.addEventListener("submit", (e) => { e.preventDefault(); compute(true); });
[el.price, el.discount, el.qty, el.tax].forEach((i) => i.addEventListener("input", () => compute()));
el.currency.addEventListener("change", () => { updateSymbol(); compute(); });

document.querySelectorAll(".chips button").forEach((b) =>
  b.addEventListener("click", () => { el.discount.value = b.dataset.d; compute(); }));

$("resetBtn").addEventListener("click", () => {
  el.form.reset(); el.qty.value = 1;
  [el.price, el.discount, el.qty, el.tax].forEach((i) => setError(i, ""));
  updateSymbol(); clearResult(); el.price.focus();
});
$("clearHistory").addEventListener("click", () => {
  try { localStorage.removeItem(HISTORY_KEY); } catch {}
  renderHistory();
});

el.copy.addEventListener("click", async () => {
  if (!lastResult) return;
  const t = `Original: ${money(lastResult.original)} | Discount (${lastResult.percent}%): ${money(lastResult.discount)} | Final: ${money(lastResult.total)}`;
  try { await navigator.clipboard.writeText(t); el.toast.textContent = "Copied to clipboard."; }
  catch { el.toast.textContent = "Copy not supported in this browser."; }
  setTimeout(() => (el.toast.textContent = ""), 2000);
});

/* Theme */
const root = document.documentElement;
try { root.dataset.theme = localStorage.getItem("pricedropper.theme") ||
  (matchMedia("(prefers-color-scheme: dark)").matches ? "dark" : "light"); } catch {}
$("themeBtn").addEventListener("click", () => {
  root.dataset.theme = root.dataset.theme === "dark" ? "light" : "dark";
  try { localStorage.setItem("pricedropper.theme", root.dataset.theme); } catch {}
});

updateSymbol(); renderHistory();
</script>
</body>
</html>
