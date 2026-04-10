import React from 'react';
import './Footer.css';

export default function Footer() {
  return (
    <footer className="footer glass">
      <div className="footer__inner">
        <div className="footer__brand">
          <span className="footer__logo-icon">◈</span>
          <span className="footer__logo-text">The Fluid Curator</span>
          <p className="footer__tagline">Entertainment, organized.</p>
        </div>
        <div className="footer__cols">
          <div className="footer__col">
            <h4>Browse</h4>
            <a href="/movies">Movies</a>
            <a href="/tv">TV Shows</a>
            <a href="/games">Games</a>
            <a href="/podcasts">Podcasts</a>
          </div>
          <div className="footer__col">
            <h4>Stack</h4>
            <span>C++ / Crow</span>
            <span>MySQL</span>
            <span>React 18</span>
          </div>
          <div className="footer__col">
            <h4>Status</h4>
            <span className="footer__status">
              <span className="footer__dot" /> API Live
            </span>
          </div>
        </div>
      </div>
      <div className="footer__bottom">
        <span>© {new Date().getFullYear()} The Fluid Curator</span>
        <span>Built with C++ · MySQL · React</span>
      </div>
    </footer>
  );
}
