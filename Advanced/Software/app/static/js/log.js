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
  tr.innerHTML = `
    <td>${ts}</td>
    <td>${m.device || '—'}</td>
    <td>${m.seq ?? '—'}</td>
    <td>${m.Vrms_V?.toFixed(2) ?? '—'}</td>
    <td>${m.Irms_A?.toFixed(3) ?? '—'}</td>
    <td>${m.Pavg_W?.toFixed(2) ?? '—'}</td>
  `;
  insertTop(tr);
};