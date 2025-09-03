// app/static/js/log.js
const tbody = document.querySelector('#log-table tbody');
const MAX_ROWS = 200;

function insertTop(row) {
  if (tbody.firstChild) tbody.insertBefore(row, tbody.firstChild);
  else tbody.appendChild(row);
  while (tbody.rows.length > MAX_ROWS) tbody.deleteRow(-1);
}

const es = new EventSource('/api/stream');
es.onmessage = (ev) => {
  const m = JSON.parse(ev.data.replace(/'/g,'"'));
  const tr = document.createElement('tr');
  const ts = new Date((m.ts || Date.now()/1000) * 1000).toLocaleTimeString();

  // Build cells with data-label so the CSS can render card layout on phones
  [
    ["Time", ts],
    ["Device", m.device || "—"],
    ["Seq", (m.seq ?? "—")],
    ["Vrms (V)", (m.Vrms_V?.toFixed(2) ?? "—")],
    ["Irms (A)", (m.Irms_A?.toFixed(3) ?? "—")],
    ["Pavg (W)", (m.Pavg_W?.toFixed(2) ?? "—")]
  ].forEach(([label, value]) => {
    const td = document.createElement("td");
    td.setAttribute("data-label", label);
    td.textContent = value;
    tr.appendChild(td);
  });

  insertTop(tr);
};