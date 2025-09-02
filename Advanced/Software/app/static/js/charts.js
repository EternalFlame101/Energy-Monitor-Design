// app/static/js/charts.js
const init = (id, y) => Plotly.newPlot(id, [{x:[], y:[], mode:'lines'}], {
  margin:{t:20,r:10,l:50,b:40},
  xaxis:{title:'t (s)'},
  yaxis:{title:y}
});
init('chart_v','V'); init('chart_i','A'); init('chart_p','W');

const vEl = document.getElementById('v');
const iEl = document.getElementById('i');
const pEl = document.getElementById('p');

const es = new EventSource('/api/stream');
es.onmessage = (ev) => {
  const m = JSON.parse(ev.data.replace(/'/g,'"'));
  const t = m.ts || (m.t_ms ? m.t_ms/1000 : Date.now()/1000);

  vEl.textContent = `${m.Vrms_V.toFixed(2)} V`;
  iEl.textContent = `${m.Irms_A.toFixed(3)} A`;
  pEl.textContent = `${m.Pavg_W.toFixed(2)} W`;

  Plotly.extendTraces('chart_v', {x:[[t]], y:[[m.Vrms_V]]}, [0]);
  Plotly.extendTraces('chart_i', {x:[[t]], y:[[m.Irms_A]]}, [0]);
  Plotly.extendTraces('chart_p', {x:[[t]], y:[[m.Pavg_W]]}, [0]);

  Plotly.relayout('chart_v', {'xaxis.range':[t-60, t]});
  Plotly.relayout('chart_i', {'xaxis.range':[t-60, t]});
  Plotly.relayout('chart_p', {'xaxis.range':[t-60, t]});
};