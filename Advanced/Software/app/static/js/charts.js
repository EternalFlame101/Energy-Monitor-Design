// View page charts with per-chart Follow Live, Reset Zoom, and a global Follow Live (All).
// Mobile fix: any touch inside a chart immediately disables follow,
// and we persist the current zoom across resizes / URL bar collapse / orientation changes.

function isPhone(){ return window.matchMedia('(max-width:480px)').matches; }
function resolvedTheme(){ return (document.documentElement.getAttribute('data-theme') === 'dark') ? 'dark':'light'; }

/* ---------- layout + style ---------- */
function chartLayout(yTitle){
  const phone=isPhone();
  const dark=resolvedTheme()==='dark';
  const paper='rgba(0,0,0,0)';
  const fontColor=dark?'#e9eaff':'#111827';
  const gridColor=dark?'rgba(233,234,255,0.12)':'#e5e7eb';
  const axisColor=dark?'#cfd1ff':'#374151';
  return {
    margin:{t:16,r:phone?6:10,l:phone?34:50,b:phone?26:40},
    paper_bgcolor:paper,plot_bgcolor:paper,font:{color:fontColor},
    xaxis:{title:'t (s)',ticks:'outside',
      tickfont:{size:phone?10:12,color:axisColor},
      titlefont:{size:phone?11:13,color:axisColor},
      gridcolor:gridColor,zerolinecolor:gridColor},
    yaxis:{title:{text:yTitle,standoff:phone?4:8},
      titlefont:{size:phone?11:13,color:axisColor},
      tickfont:{size:phone?10:12,color:axisColor},
      gridcolor:gridColor,zerolinecolor:gridColor,automargin:true},
    showlegend:false
  };
}
function traceStyle(idx){
  const dark=resolvedTheme()==='dark';
  const light=['#6C5CE7','#00BFA6','#FF7A59'];
  const darkc=['#B2A4FF','#6EE7B7','#FCA5A5'];
  return {line:{color:(dark?darkc:light)[idx],width:2}};
}

/* ---------- state ---------- */
const charts={
  chart_v:{id:'chart_v',y:'V',idx:0,autoFollow:true,lastRange:null, exploringUntil:0},
  chart_i:{id:'chart_i',y:'A',idx:1,autoFollow:true,lastRange:null, exploringUntil:0},
  chart_p:{id:'chart_p',y:'W',idx:2,autoFollow:true,lastRange:null, exploringUntil:0},
};

function setFollowUI(cfg){
  const btn=document.querySelector(`.follow-btn[data-chart="${cfg.id}"]`);
  if(!btn) return;
  btn.textContent=`Follow Live: ${cfg.autoFollow?'On':'Off'}`;
  if(cfg.autoFollow) btn.classList.add('primary'); else btn.classList.remove('primary');
}
function setFollowAllUI(){
  const allBtn=document.getElementById('followAllBtn');
  if(!allBtn) return;
  const allOn=Object.values(charts).every(c=>c.autoFollow);
  allBtn.textContent=`Follow Live (All): ${allOn?'On':'Off'}`;
  if(allOn) allBtn.classList.add('primary'); else allBtn.classList.remove('primary');
}

/* ---------- helpers ---------- */
function getLatestX(cfg){
  const el=document.getElementById(cfg.id);
  const d=el && el.data && el.data[0] && el.data[0].x;
  if(!d || !d.length) return null;
  return d[d.length-1];
}
const PLOT_CONFIG = {
  responsive:true, displaylogo:false, doubleClick:false, showTips:false,
  modeBarButtonsToRemove:['autoScale2d','resetScale2d']
};

function resetToDefault(cfg, seconds=60){
  const el=document.getElementById(cfg.id);
  const data = (el.data || []).map(tr => ({...tr}));
  const layout = chartLayout(cfg.y);
  const xmax = getLatestX(cfg);
  if (xmax != null) layout.xaxis = {...(layout.xaxis||{}), range:[xmax-seconds,xmax]};
  else layout.xaxis = {...(layout.xaxis||{}), autorange:true};
  layout.yaxis = {...(layout.yaxis||{}), autorange:true};
  return Plotly.react(el, data, layout, PLOT_CONFIG).then(()=>{
    if (cfg.autoFollow) cfg.lastRange=null;
    else if (layout.xaxis && layout.xaxis.range) cfg.lastRange = layout.xaxis.range.slice();
  });
}

/* Read the *current* plotted x-range from the DOM (stronger than our cache) */
function currentXRange(cfg){
  const el=document.getElementById(cfg.id);
  const fl=el && el._fullLayout && el._fullLayout.xaxis;
  return (fl && fl.range && fl.range.length===2) ? fl.range.slice() : null;
}

/* ---------- init ---------- */
function initChart(cfg){
  Plotly.newPlot(cfg.id,
    [{x:[],y:[],mode:'lines',...traceStyle(cfg.idx)}],
    chartLayout(cfg.y),
    PLOT_CONFIG
  );
  const el=document.getElementById(cfg.id);

  // Any touch inside the plot area -> exploring mode immediately (mobile-safe)
  el.addEventListener('touchstart', () => {
    cfg.autoFollow=false;
    cfg.exploringUntil = Date.now() + 1200; // 1.2s grace to ignore stream snaps
    // capture the current range as soon as possible
    const r = currentXRange(cfg);
    if (r) cfg.lastRange = r;
    setFollowUI(cfg); setFollowAllUI();
  }, {passive:true});

  // For completeness, mouse down on desktop also sets exploring (doesn’t hurt)
  el.addEventListener('mousedown', () => {
    cfg.autoFollow=false;
    cfg.exploringUntil = Date.now() + 800;
    const r = currentXRange(cfg);
    if (r) cfg.lastRange = r;
    setFollowUI(cfg); setFollowAllUI();
  });

  // Plotly relayout (zoom/pan) -> exploring
  el.addEventListener('plotly_relayout',ev=>{
    const e=ev.detail||ev;
    const hasRange=e['xaxis.range[0]']!==undefined||e['xaxis.range[1]']!==undefined||
                   (e['xaxis.range'] && e['xaxis.range'].length===2);
    if(hasRange){
      cfg.autoFollow=false;
      const r = currentXRange(cfg);
      if (r) cfg.lastRange = r;
      setFollowUI(cfg); setFollowAllUI();
    }
  });
  // Continuous relayout while pinching
  el.addEventListener('plotly_relayouting',()=>{
    cfg.autoFollow=false;
    cfg.exploringUntil = Date.now() + 1200;
    const r = currentXRange(cfg);
    if (r) cfg.lastRange = r;
    setFollowUI(cfg); setFollowAllUI();
  });

  // buttons
  const followBtn=document.querySelector(`.follow-btn[data-chart="${cfg.id}"]`);
  const resetBtn=document.querySelector(`button[data-reset="${cfg.id}"]`);
  if(followBtn){
    followBtn.addEventListener('click',()=>{
      cfg.autoFollow=!cfg.autoFollow;
      if(cfg.autoFollow){ cfg.lastRange=null; resetToDefault(cfg); }
      setFollowUI(cfg); setFollowAllUI();
    });
  }
  if(resetBtn){
    resetBtn.addEventListener('click',()=>{ resetToDefault(cfg); });
  }

  setFollowUI(cfg);
}

Object.values(charts).forEach(initChart);

/* ---------- Global Follow ---------- */
(function(){
  const btn=document.getElementById('followAllBtn');
  if(!btn) return;
  btn.addEventListener('click',()=>{
    const anyOff=Object.values(charts).some(c=>!c.autoFollow);
    const turnOn=anyOff;
    for(const c of Object.values(charts)){
      c.autoFollow=turnOn;
      if(turnOn){ c.lastRange=null; resetToDefault(c); }
      setFollowUI(c);
    }
    setFollowAllUI();
  });
  setFollowAllUI();
})();

/* ---------- update stream ---------- */
const vEl = document.getElementById('v');
const iEl = document.getElementById('i');
const pEl = document.getElementById('p');

const es = new EventSource('/api/stream');

es.onmessage = ev => {
  const m = JSON.parse(ev.data.replace(/'/g,'"'));

  // Convert comma-separated strings into numeric arrays
  const tArr = m.timePoints ? m.timePoints.split(',').map(Number) : [m.t_ms ? m.t_ms/1000 : Date.now()/1000];
  const vArr = m.voltagePoints ? m.voltagePoints.split(',').map(Number) : [m.Vrms_V];
  const iArr = m.currentPoints ? m.currentPoints.split(',').map(Number) : [m.Irms_A];
  const pArr = m.powerPoints ? m.powerPoints.split(',').map(Number) : [m.Pavg_W];

  // Update latest readings
  const lastIdx = tArr.length - 1;
  if(vEl && iEl && pEl){
    vEl.textContent = `${vArr[lastIdx].toFixed(2)} V`;
    iEl.textContent = `${iArr[lastIdx].toFixed(3)} A`;
    pEl.textContent = `${pArr[lastIdx].toFixed(2)} W`;
  }

  // Extend traces with arrays
  Plotly.extendTraces('chart_v', {x:[tArr], y:[vArr]}, [0]);
  Plotly.extendTraces('chart_i', {x:[tArr], y:[iArr]}, [0]);
  Plotly.extendTraces('chart_p', {x:[tArr], y:[pArr]}, [0]);

  const followWindow = 60;
  for(const key of Object.keys(charts)){
    const cfg = charts[key];

    if (Date.now() < cfg.exploringUntil) continue;

    if(cfg.autoFollow){
      Plotly.relayout(cfg.id, {'xaxis.range':[tArr[lastIdx]-followWindow, tArr[lastIdx]]});
    } else {
      if (!cfg.lastRange){
        const r = currentXRange(cfg);
        if (r) cfg.lastRange = r;
      }
    }
  }
};

/* ---------- restyle on theme/resize/orientation ---------- */
function restyleCharts(preserveRange=true){
  for(const key of Object.keys(charts)){
    const cfg=charts[key];
    const el=document.getElementById(cfg.id); if(!el) continue;
    const layout=chartLayout(cfg.y);

    if(preserveRange && !cfg.autoFollow){
      // Prefer the *current* rendered range; fallback to cached lastRange.
      const live = currentXRange(cfg);
      const r = live || cfg.lastRange;
      if (r) {
        layout.xaxis=layout.xaxis||{}; layout.xaxis.range=r.slice();
        cfg.lastRange = r.slice();
      }
    }
    Plotly.react(el, el.data.map(tr=>({...tr})), layout, PLOT_CONFIG);
  }
}
let resizeTimer;
function debouncedRestyle(){
  clearTimeout(resizeTimer);
  resizeTimer=setTimeout(()=>restyleCharts(true),120);
}
window.addEventListener('resize',debouncedRestyle);
window.addEventListener('orientationchange',debouncedRestyle);
window.addEventListener('themechange',()=>restyleCharts(true));