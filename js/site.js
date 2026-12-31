// Shared site interactions: theme toggle, smooth scroll & scroll spy, BibTeX copy
document.addEventListener('DOMContentLoaded', function() {
  // === Theme Toggle ===
  const themeToggle = document.getElementById('theme-toggle');
  if (themeToggle) {
    const prefersDarkScheme = window.matchMedia('(prefers-color-scheme: dark)');
    const currentTheme = document.documentElement.getAttribute('data-theme')
      || localStorage.getItem('theme')
      || (prefersDarkScheme.matches ? 'dark' : 'light');

    const updateThemeIcon = (theme) => {
      themeToggle.textContent = theme === 'dark' ? '☀️' : '🌙';
      themeToggle.setAttribute('title', theme === 'dark' ? 'Switch to light mode' : 'Switch to dark mode');
    };

    document.documentElement.setAttribute('data-theme', currentTheme);
    updateThemeIcon(currentTheme);

    themeToggle.addEventListener('click', function() {
      const theme = document.documentElement.getAttribute('data-theme');
      const newTheme = theme === 'dark' ? 'light' : 'dark';
      document.documentElement.setAttribute('data-theme', newTheme);
      localStorage.setItem('theme', newTheme);
      updateThemeIcon(newTheme);
    });
  }

  // === Smooth Scrolling & Scroll Spy (Home page only) ===
  const homeHeader = document.querySelector('header#home');
  if (homeHeader) {
    const navLinks = document.querySelectorAll('.main-nav a[href*="#"]');
    const homeLink = document.querySelector('.main-nav a[href="./"]');
    const allHomeNavLinks = homeLink ? [homeLink, ...navLinks] : [...navLinks];

    navLinks.forEach(anchor => {
      anchor.addEventListener('click', function(e) {
        const targetId = this.getAttribute('href').replace(/^\.\//, '');
        if (!targetId || targetId === '#') return;
        const targetElement = document.querySelector(targetId);
        if (targetElement) {
          e.preventDefault();
          targetElement.scrollIntoView({ behavior: 'smooth', block: 'start' });
          history.replaceState(null, '', targetId);
        }
      });
    });

    const sections = document.querySelectorAll('header#home, section[id]');
    const setActiveNav = (link) => {
      allHomeNavLinks.forEach(item => {
        item.classList.remove('active-scroll');
        item.classList.remove('active');
      });
      if (link) {
        link.classList.add('active-scroll');
        link.classList.add('active');
      }
    };

    const observer = new IntersectionObserver(entries => {
      entries.forEach(entry => {
        if (!entry.isIntersecting) return;
        const id = entry.target.getAttribute('id');
        if (id === 'home') {
          setActiveNav(homeLink);
        } else {
          const navLink = document.querySelector(`.main-nav a[href="./#${id}"]`)
            || document.querySelector(`.main-nav a[href="#${id}"]`);
          if (navLink) setActiveNav(navLink);
        }
      });
    }, {
      rootMargin: '-80px 0px -55% 0px',
      threshold: 0.05
    });

    sections.forEach(section => observer.observe(section));
  }

  // === One-Click BibTeX Copy ===
  document.addEventListener('click', function(e) {
    const btn = e.target.closest('.bibtex-btn');
    if (!btn) return;
    const bibtex = btn.getAttribute('data-bibtex');
    if (!bibtex) return;

    const showCopied = () => {
      if (!btn.dataset.originalHtml) {
        btn.dataset.originalHtml = btn.innerHTML;
      }
      btn.classList.add('copied');
      btn.innerHTML = '<i class="fas fa-check"></i> Copied';
      clearTimeout(btn._copyTimer);
      btn._copyTimer = setTimeout(() => {
        btn.classList.remove('copied');
        btn.innerHTML = btn.dataset.originalHtml;
      }, 1800);
    };

    copyText(bibtex, showCopied);
  });

  function copyText(text, onDone) {
    if (navigator.clipboard && window.isSecureContext) {
      navigator.clipboard.writeText(text).then(onDone).catch(() => fallbackCopy(text, onDone));
    } else {
      fallbackCopy(text, onDone);
    }
  }

  function fallbackCopy(text, onDone) {
    const textarea = document.createElement('textarea');
    textarea.value = text;
    textarea.style.position = 'fixed';
    textarea.style.opacity = '0';
    document.body.appendChild(textarea);
    textarea.focus();
    textarea.select();
    try {
      document.execCommand('copy');
      onDone();
    } catch (_) {
      // Ignore copy failure in restricted contexts
    }
    document.body.removeChild(textarea);
  }
});
