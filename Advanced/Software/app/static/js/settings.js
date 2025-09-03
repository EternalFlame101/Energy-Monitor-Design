// Handles theme + API base URL settings
(function(){
    const apiBase  = document.getElementById('apiBase');
    const btnLight = document.getElementById('btnLight');
    const btnDark  = document.getElementById('btnDark');
    const btnSys   = document.getElementById('btnSystem');
    const saveApi  = document.getElementById('saveApiBtn');
  
    try { apiBase.value = localStorage.getItem('apiBase') || '/api'; } catch (_) {}
  
    btnLight.addEventListener('click', () => window.applyTheme('light'));
    btnDark .addEventListener('click', () => window.applyTheme('dark'));
    btnSys  .addEventListener('click', () => window.applyTheme('system'));
  
    saveApi.addEventListener('click', () => {
      try {
        localStorage.setItem('apiBase', apiBase.value || '/api');
        alert('API base saved.');
      } catch (e) { alert('Could not save.'); }
    });
  })();  