import React, { useState, useEffect } from 'react';
import { Link, useLocation, useNavigate } from 'react-router-dom';
import './NavBar.css';

const NAV_LINKS = [
  { label: 'All',      path: '/',          type: null      },
  { label: 'Movies',   path: '/movies',    type: 'MOVIE'   },
  { label: 'TV Shows', path: '/tv',        type: 'TVSHOW'  },
  { label: 'Games',    path: '/games',     type: 'GAME'    },
  { label: 'Podcasts', path: '/podcasts',  type: 'PODCAST' },
];

export default function NavBar({ onSearch }) {
  const location  = useLocation();
  const navigate  = useNavigate();
  const [query,    setQuery]    = useState('');
  const [scrolled, setScrolled] = useState(false);

  useEffect(() => {
    const handler = () => setScrolled(window.scrollY > 20);
    window.addEventListener('scroll', handler);
    return () => window.removeEventListener('scroll', handler);
  }, []);

  function handleSearch(e) {
    e.preventDefault();
    onSearch?.(query);
  }

  return (
    <nav className={`navbar glass ${scrolled ? 'navbar--scrolled' : ''}`}>
      <div className="navbar__inner">
        {/* Logo */}
        <Link to="/" className="navbar__logo">
          <span className="navbar__logo-icon">◈</span>
          <span className="navbar__logo-text">The Fluid Curator</span>
        </Link>

        {/* Links */}
        <ul className="navbar__links">
          {NAV_LINKS.map(({ label, path }) => (
            <li key={path}>
              <Link
                to={path}
                className={`navbar__link ${location.pathname === path ? 'navbar__link--active' : ''}`}
              >
                {label}
              </Link>
            </li>
          ))}
        </ul>

        {/* Search */}
        <form className="navbar__search" onSubmit={handleSearch}>
          <span className="navbar__search-icon">⌕</span>
          <input
            type="text"
            placeholder="Search titles…"
            value={query}
            onChange={e => setQuery(e.target.value)}
            className="navbar__search-input"
          />
        </form>
      </div>
    </nav>
  );
}
