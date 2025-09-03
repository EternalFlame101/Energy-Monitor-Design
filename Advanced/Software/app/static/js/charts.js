// app/static/js/charts.js
// Keeps user zoom/pan while you stay on the View page.
// Auto-follows the latest 60s only if you haven't zoomed yet (or after double-click autorange).

/* ---------- helpers ---------- */
function isPhone() {
  return window.matchMedia('(max-width: 480px)').matches;
}
function resolvedTheme() {
  const attr = document.documentElement.getAttribute('data-theme'); // 'light'|'dark'
  return (attr === 'dark') ? 'dark' : 'light';
}

/* ---------- layout + style ---------- */
function chartLayout(yTitle) {
  const phone = isPhone();
  const theme = resolvedTheme();
  const dark = theme === 'dark';
  const paper = 'rgba(0,0,0,0)';  // transparent; card background shows through

  const fontColor = dark ? '#e9eaff' : '#111827';
  const gridColor = dark ? 'rgba(233,234,255,0.12)' : '#e5e7eb';
  const axisColor = dark ? '#cfd1ff' : '#374151';

  return {
    margin: { t: 16, r: phone ? 6 : 10, l: phone ? 34 : 50, b: phone ? 26 : 40 },
    paper_bgcolor: paper,
    plot_bgcolor: paper,
    font: { color: fontColor },
    xaxis: {
      title: 't (s)',
      ticks: 'outside',
      tickfont:  { size: phone ? 10 : 12, color: axisColor },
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
  const dark = resolvedTheme() === 'dark';
  const lightPalette = ['#6C5CE7', '#00BFA6', '#FF7A59'];
  const darkPalette  = ['#B2A4FF', '#6EE7B7', '#FCA5A5'];
  return { line: { color: (dark ? darkPalette : lightPalette)[index], width: 2 } };
}

/* ---------- per-chart state ---------- */
const charts = {
  chart_v: { id: 'chart_v', y: 'V', idx: 0, autoFollow: true, lastRange: null },
  chart_i: { id: 'chart_i', y: 'A', idx: 1, autoFollow: true, lastRange: null },
  chart_p: { id: 'chart_p', y: 'W', idx: 2, autoFollow: true, lastRange: null },
};

/* ---------- init ---------- */
function initChart(cfg) {
  Plotly.newPlot(
    cfg.id,
    [{ x: [], y: [], mode: 'lines', ...traceStyle(cfg.idx) }],
    chartLayout(cfg.y),
    { responsive: true, displaylogo: false }
  );
  // Listen for user zoom/pan
  const el = document.getElementById(cfg.id);
  el.addEventListener('plotly_relayout', (ev) => {
    // If user set a range, stop auto-follow and remember it
    const hasRange =
      ev['xaxis.range[0]'] !== undefined || ev['xaxis.range[1]'] !== undefined ||
      (ev['xaxis.range'] && ev['xaxis.range'].length === 2);

    if (hasRange) {
      cfg.autoFollow = false;
      // Pull current range from Plotly so we always have the actual numbers
      const gd = el._fullLayout;
      const r0 = (gd.xaxis && gd.xaxis.range) ? gd.xaxis.range[0] : undefined;
      const r1 = (gd.xaxis && gd.xaxis.range) ? gd.xaxis.range[1] : undefined;
      if (r0 !== undefined && r1 !== undefined) cfg.lastRange = [r0, r1];
      return;
    }

    // Double-click (autorange true) should turn auto-follow back on
    if (ev['xaxis.autorange'] === true) {
      cfg.autoFollow = true;
      cfg.lastRange = null;
    }
  });
}

Object.values(charts).forEach(initChart);

/* ---------- update stream ---------- */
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

  // Append points
  Plotly.extendTraces('chart_v', {x:[[t]], y:[[m.Vrms_V]]}, [0]);
  Plotly.extendTraces('chart_i', {x:[[t]], y:[[m.Irms_A]]}, [0]);
  Plotly.extendTraces('chart_p', {x:[[t]], y:[[m.Pavg_W]]}, [0]);

  // Respect user zoom: only auto-scroll when autoFollow is true
  const followWindow = 60; // seconds
  const cV = charts.chart_v, cI = charts.chart_i, cP = charts.chart_p;

  if (cV.autoFollow) Plotly.relayout('chart_v', {'xaxis.range':[t-followWindow, t]});
  if (cI.autoFollow) Plotly.relayout('chart_i', {'xaxis.range':[t-followWindow, t]});
  if (cP.autoFollow) Plotly.relayout('chart_p', {'xaxis.range':[t-followWindow, t]});
};

/* ---------- react to theme/resize without breaking zoom ---------- */
function restyleCharts(preserveRange = true) {
  for (const key of Object.keys(charts)) {
    const cfg = charts[key];
    const el = document.getElementById(cfg.id);
    if (!el) continue;

    // Re-apply layout (colors, margins)
    const layout = chartLayout(cfg.y);

    // Preserve current range if user is zoomed and we want to preserve
    if (preserveRange && !cfg.autoFollow) {
      // Prefer Plotly's current range
      const gd = el._fullLayout;
      const r0 = (gd.xaxis && gd.xaxis.range) ? gd.xaxis.range[0] : (cfg.lastRange && cfg.lastRange[0]);
      const r1 = (gd.xaxis && gd.xaxis.range) ? gd.xaxis.range[1] : (cfg.lastRange && cfg.lastRange[1]);
      if (r0 !== undefined && r1 !== undefined) {
        layout.xaxis = layout.xaxis || {};
        layout.xaxis.range = [r0, r1];
        cfg.lastRange = [r0, r1];
      }
    }

    Plotly.relayout(cfg.id, layout);
    Plotly.restyle(cfg.id, traceStyle(cfg.idx), [0]);
  }
}

let resizeTimer;
window.addEventListener('resize', () => {
  clearTimeout(resizeTimer);
  resizeTimer = setTimeout(() => restyleCharts(true), 100);
});

// Theme change from settings/system
window.addEventListener('themechange', () => restyleCharts(true));