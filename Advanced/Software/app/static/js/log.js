// Hamburger menu + theme helper used by Settings
(function(){
  const btn = document.querySelector('[data-nav-toggle]');
  const nav = document.querySelector('[data-site-nav]');

  if (btn && nav) {
    btn.addEventListener('click', () => {
      const open = btn.getAttribute('aria-expanded') === 'true';
      btn.setAttribute('aria-expanded', String(!open));
      nav.classList.toggle('open');
    });
    document.addEventListener('click', (e) => {
      if (!nav.classList.contains('open')) return;
      if (!e.target.closest('.header')) {
        nav.classList.remove('open');
        btn.setAttribute('aria-expanded','false');
      }
    });
  }

  // Expose a consistent theme setter for Settings
  window.applyTheme = function(mode){
    // mode: 'light' | 'dark' | 'system'
    try { localStorage.setItem('theme', mode); } catch (_) {}

    const mq = window.matchMedia && window.matchMedia('(prefers-color-scheme: dark)');
    const resolved = (mode === 'system') ? (mq && mq.matches ? 'dark' : 'light') : mode;

    document.documentElement.setAttribute('data-theme', resolved);
    document.documentElement.style.colorScheme = resolved; // align UA controls

    // Keep "system" synced on this page too
    if (mode === 'system' && mq && !window.__themeSyncAttached) {
      mq.addEventListener('change', (e) => {
        const sysMode = e.matches ? 'dark' : 'light';
        document.documentElement.setAttribute('data-theme', sysMode);
        document.documentElement.style.colorScheme = sysMode;
        window.dispatchEvent(new CustomEvent('themechange', { detail: { theme: sysMode, mode: 'system' } }));
      });
      window.__themeSyncAttached = true;
    }

    // Let charts and others restyle
    window.dispatchEvent(new CustomEvent('themechange', { detail: { theme: resolved, mode } }));
  };
})();