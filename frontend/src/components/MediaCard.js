import React from 'react';
import { useNavigate } from 'react-router-dom';
import './MediaCard.css';

const TYPE_COLORS = {
  GAME:    { bg: 'rgba(99,102,241,0.12)',  text: '#818CF8', label: '🎮 Game'    },
  MOVIE:   { bg: 'rgba(254,126,79,0.12)', text: '#FE7E4F', label: '🎬 Movie'   },
  TVSHOW:  { bg: 'rgba(52,211,153,0.12)', text: '#34D399', label: '📺 TV Show' },
  PODCAST: { bg: 'rgba(251,191,36,0.12)', text: '#FBBF24', label: '🎙️ Podcast' },
};

function ScoreRing({ score }) {
  const pct  = Math.min(score / 10, 1);
  const r    = 22;
  const circ = 2 * Math.PI * r;
  const dash = pct * circ;

  const color = score >= 8.5 ? '#34D399' : score >= 7 ? '#6366F1' : '#FE7E4F';

  return (
    <div className="score-ring" title={`${score}/10`}>
      <svg width="56" height="56" viewBox="0 0 56 56">
        <circle cx="28" cy="28" r={r} fill="none" stroke="rgba(255,255,255,0.07)" strokeWidth="3" />
        <circle
          cx="28" cy="28" r={r} fill="none"
          stroke={color} strokeWidth="3"
          strokeDasharray={`${dash} ${circ}`}
          strokeLinecap="round"
          transform="rotate(-90 28 28)"
        />
      </svg>
      <span className="score-ring__num" style={{ color }}>{score.toFixed(1)}</span>
    </div>
  );
}

export default function MediaCard({ item }) {
  const navigate = useNavigate();
  const typeInfo = TYPE_COLORS[item.type] || TYPE_COLORS.MOVIE;

  return (
    <article
      className="media-card animate-fade-up"
      onClick={() => navigate(`/media/${item.id}`)}
      role="button"
      tabIndex={0}
      onKeyDown={e => e.key === 'Enter' && navigate(`/media/${item.id}`)}
    >
      {/* Poster */}
      <div className="media-card__poster">
        {item.posterURL
          ? <img src={item.posterURL} alt={item.title} loading="lazy" />
          : <div className="media-card__poster-placeholder">{item.title[0]}</div>
        }
        <div className="media-card__poster-overlay" />
        {/* Score floating on poster */}
        <div className="media-card__score-float">
          <ScoreRing score={item.avgScore || 0} />
        </div>
      </div>

      {/* Body */}
      <div className="media-card__info">
        <div className="media-card__meta">
          <span className="pill" style={{ background: typeInfo.bg, color: typeInfo.text, border: 'none', fontSize: '11px' }}>
            {typeInfo.label}
          </span>
          <span className="media-card__year">{item.releaseDate?.slice(0, 4)}</span>
        </div>

        <h3 className="media-card__title">{item.title}</h3>

        {/* Type-specific subtitle */}
        <p className="media-card__sub">
          {item.type === 'GAME'    && `${item.developer} · ${item.platform?.split(',')[0]}`}
          {item.type === 'MOVIE'   && `${item.director} · ${item.duration} min`}
          {item.type === 'TVSHOW'  && `${item.network} · ${item.seasons} season${item.seasons !== 1 ? 's' : ''}`}
          {item.type === 'PODCAST' && `${item.host} · ${item.episodes} episodes`}
        </p>

        <p className="media-card__synopsis">{item.synopsis}</p>

        {/* Pros & Cons Section */}
        <div className="media-card__pros-cons">
          {item.pros && (
            <ul className="media-card__list media-card__list--pros">
              {item.pros.split('|').map((pro, idx) => (
                <li key={idx}><span>✓</span> {pro.trim()}</li>
              ))}
            </ul>
          )}
          {item.cons && (
            <ul className="media-card__list media-card__list--cons">
              {item.cons.split('|').map((con, idx) => (
                <li key={idx}><span>✗</span> {con.trim()}</li>
              ))}
            </ul>
          )}
        </div>

        <div className="media-card__footer">
          <span className="media-card__age">{item.ageRating}</span>
          <span className="media-card__cta">View Details →</span>
        </div>
      </div>
    </article>
  );
}
