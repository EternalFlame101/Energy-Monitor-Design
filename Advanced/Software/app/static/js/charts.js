// app/static/js/charts.js

function isPhone() {
  return window.matchMedia('(max-width: 480px)').matches;
}

function resolvedTheme() {
  const attr = document.documentElement.getAttribute('data-theme'); // 'light'|'dark'
  return (attr === 'dark') ? 'dark' : 'light';
}

function chartLayout(yTitle) {
  const phone = isPhone();
  const theme = resolvedTheme();

  const dark = theme === 'dark';
  const paper = 'rgba(0,0,0,0)';                       // let card bg show through
  const plot  = 'rgba(0,0,0,0)';

  const fontColor  = dark ? '#e9eaff' : '#111827';
  const gridColor  = dark ? 'rgba(233,234,255,0.12)' : '#e5e7eb';
  const axisColor  = dark ? '#cfd1ff' : '#374151';

  return {
    margin: { t: 16, r: phone ? 6 : 10, l: phone ? 34 : 50, b: phone ? 26 : 40 },
    paper_bgcolor: paper,
    plot_bgcolor: plot,
    font: { color: fontColor },
    xaxis: {
      title: 't (s)',
      ticks: 'outside',
      tickfont: { size: phone ? 10 : 12, color: axisColor },
      titlefont: { size: phone ? 11 : 13, color: axisColor },
      gridcolor: gridColor,
      zerolinecolor: gridColor
    },
    yaxis: {
      title: { text: yTitle, standoff: phone ? 4 : 8 },
      titlefont: { size: phone ? 11 : 13, color: axisColor },
      tickfont:  { size: phone ? 10 : 12, color: axisColor },
      gridcolor: gridColor,
      zerolinecolor: gridColor,
      automargin: true
    },
    showlegend: false
  };
}

function traceStyle(index) {
  const theme = resolvedTheme();
  const dark = theme === 'dark';
  // Choose pleasant series colors for light/dark (Biloba family)
  const lightPalette = ['#6C5CE7', '#00BFA6', '#FF7A59'];
  const darkPalette  = ['#B2A4FF', '#6EE7B7', '#FCA5A5'];
  return { line: { color: (dark ? darkPalette : lightPalette)[index], width: 2 } };
}

function init(id, y, idx) {
  return Plotly.newPlot(
    id,
    [{ x: [], y: [], mode: 'lines', ...traceStyle(idx) }],
    chartLayout(y),
    { responsive: true, displaylogo: false }
  );
}

init('chart_v', 'V', 0); init('chart_i', 'A', 1); init('chart_p', 'W', 2);

const vEl = document.getElementById('v');
const iEl = document.getElementById('i');
const pEl = document.getElementById('p');

const es = new EventSource('/api/stream');
es.onmessage = (ev) => {
  const m = JSON.parse(ev.data.replace(/'/g,'"'));
  const t = m.ts || (m.t_ms ? m.t_ms/1000 : Date.now()/1000);

  if (vEl && iEl && pEl) {
    vEl.textContent = `${m.Vrms_V.toFixed(2)} V`;
    iEl.textContent = `${m.Irms_A.toFixed(3)} A`;
    pEl.textContent = `${m.Pavg_W.toFixed(2)} W`;
  }

  Plotly.extendTraces('chart_v', {x:[[t]], y:[[m.Vrms_V]]}, [0]);
  Plotly.extendTraces('chart_i', {x:[[t]], y:[[m.Irms_A]]}, [0]);
  Plotly.extendTraces('chart_p', {x:[[t]], y:[[m.Pavg_W]]}, [0]);

  Plotly.relayout('chart_v', {'xaxis.range':[t-60, t]});
  Plotly.relayout('chart_i', {'xaxis.range':[t-60, t]});
  Plotly.relayout('chart_p', {'xaxis.range':[t-60, t]});
};

// Re-apply layout + line colors when the theme or size changes
function restyleCharts() {
  Plotly.relayout('chart_v', chartLayout('V'));
  Plotly.relayout('chart_i', chartLayout('A'));
  Plotly.relayout('chart_p', chartLayout('W'));
  Plotly.restyle('chart_v', traceStyle(0), [0]);
  Plotly.restyle('chart_i', traceStyle(1), [0]);
  Plotly.restyle('chart_p', traceStyle(2), [0]);
}

let resizeTimer;
window.addEventListener('resize', () => {
  clearTimeout(resizeTimer);
  resizeTimer = setTimeout(restyleCharts, 100);
});

window.addEventListener('themechange', restyleCharts);