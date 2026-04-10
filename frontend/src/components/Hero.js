import React from 'react';
import { useNavigate } from 'react-router-dom';
import './Hero.css';

export default function Hero({ featured }) {
  const navigate = useNavigate();
  if (!featured) return null;

  return (
    <section className="hero">
      {/* Background art */}
      {featured.posterURL && (
        <div className="hero__bg">
          <img src={featured.posterURL} alt="" aria-hidden="true" />
          <div className="hero__bg-overlay" />
        </div>
      )}

      <div className="hero__content animate-fade-up">
        <div className="hero__badges">
          <span className="pill pill-indigo">✦ Trending Now</span>
          <span className="pill pill-coral">{featured.type}</span>
          <span className="pill pill-indigo">⭐ {featured.avgScore?.toFixed(1)}</span>
        </div>

        <h1 className="hero__title">{featured.title}</h1>

        <p className="hero__synopsis">{featured.synopsis}</p>

        <div className="hero__meta">
          {featured.type === 'GAME'   && <><span>{featured.developer}</span><span>·</span><span>{featured.platform?.split(',')[0]}</span></>}
          {featured.type === 'MOVIE'  && <><span>{featured.director}</span><span>·</span><span>{featured.duration} min</span></>}
          {featured.type === 'TVSHOW' && <><span>{featured.network}</span><span>·</span><span>{featured.seasons} Seasons</span></>}
          {featured.type === 'PODCAST'&& <><span>{featured.host}</span><span>·</span><span>{featured.episodes} Episodes</span></>}
          <span>·</span>
          <span>{featured.releaseDate?.slice(0, 4)}</span>
          <span>·</span>
          <span className="hero__age">{featured.ageRating}</span>
        </div>

        <div className="hero__actions">
          <button
            className="hero__btn hero__btn--primary"
            onClick={() => navigate(`/media/${featured.id}`)}
          >
            Explore ↗
          </button>
          <button
            className="hero__btn hero__btn--ghost"
            onClick={() => navigate('/')}
          >
            Browse All
          </button>
        </div>
      </div>

      {/* Score badge */}
      <div className="hero__score animate-fade-up" style={{ animationDelay: '0.2s' }}>
        <div className="hero__score-num">{featured.avgScore?.toFixed(1)}</div>
        <div className="hero__score-label">avg score</div>
      </div>
    </section>
  );
}
