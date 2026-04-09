import React, { useState, useEffect } from 'react';
import { useParams, useNavigate } from 'react-router-dom';
import { fetchMediaById } from '../utils/api';
import './MediaDetail.css';

/* ── helpers ──────────────────────────────────────────────── */
function InfoChip({ label, value, accent }) {
  return (
    <div className="info-chip" style={accent ? { borderColor: 'rgba(99,102,241,0.3)' } : {}}>
      <span className="info-chip__label">{label}</span>
      <span className="info-chip__value">{value}</span>
    </div>
  );
}

function ScoreBar({ score, max = 10, source }) {
  const pct = Math.min((score / max) * 100, 100);
  const color = score / max >= 0.85 ? '#34D399' : score / max >= 0.7 ? '#6366F1' : '#FE7E4F';
  return (
    <div className="score-bar">
      <div className="score-bar__header">
        <span className="score-bar__source">{source}</span>
        <span className="score-bar__num" style={{ color }}>{score.toFixed(1)}</span>
      </div>
      <div className="score-bar__track">
        <div className="score-bar__fill" style={{ width: `${pct}%`, background: color }} />
      </div>
    </div>
  );
}

/* ── main component ───────────────────────────────────────── */
export default function MediaDetail() {
  const { id }     = useParams();
  const navigate   = useNavigate();
  const [item,     setItem]    = useState(null);
  const [loading,  setLoading] = useState(true);
  const [error,    setError]   = useState(null);

  useEffect(() => {
    setLoading(true);
    fetchMediaById(id)
      .then(setItem)
      .catch(e => setError(e.message))
      .finally(() => setLoading(false));
  }, [id]);

  if (loading) return (
    <div className="detail-loading">
      <div className="skeleton" style={{ height: '340px', borderRadius: 0 }} />
      <div className="detail-loading__body">
        {[60, 40, 100, 80].map((w, i) => (
          <div key={i} className="skeleton" style={{ height: i === 0 ? '32px' : '16px', width: `${w}%`, marginBottom: '14px' }} />
        ))}
      </div>
    </div>
  );

  if (error || !item) return (
    <div className="detail-error">
      <h2>⚠ Not Found</h2>
      <p>{error || 'Media item not found.'}</p>
      <button onClick={() => navigate('/')} className="detail-back-btn">← Back to Browse</button>
    </div>
  );

  const TYPE_ICON = { GAME: '🎮', MOVIE: '🎬', TVSHOW: '📺', PODCAST: '🎙️' };

  return (
    <div className="detail">
      {/* Backdrop */}
      <div className="detail__backdrop">
        {item.posterURL && <img src={item.posterURL} alt="" aria-hidden="true" />}
        <div className="detail__backdrop-overlay" />
      </div>

      {/* Back */}
      <button className="detail__back glass" onClick={() => navigate(-1)}>
        ← Back
      </button>

      {/* Header */}
      <header className="detail__header animate-fade-up">
        <div className="detail__badges">
          <span className="pill pill-indigo">{TYPE_ICON[item.type]} {item.type}</span>
          <span className="pill pill-coral">{item.ageRating}</span>
          {item.avgScore > 0 && (
            <span className="pill pill-indigo">⭐ {item.avgScore.toFixed(1)} / 10</span>
          )}
        </div>
        <h1 className="detail__title">{item.title}</h1>
        <p className="detail__synopsis">{item.synopsis}</p>
      </header>

      {/* Main Content */}
      <div className="detail__body">
        <div className="detail__main">

          {/* Info chips */}
          <section className="detail__section">
            <h2 className="detail__section-title">Details</h2>
            <div className="detail__chips">
              <InfoChip label="Released" value={item.releaseDate} />
              <InfoChip label="Type"     value={item.type}        />

              {item.type === 'GAME' && <>
                <InfoChip label="Developer" value={item.developer}                  accent />
                <InfoChip label="Publisher" value={item.publisher}                  />
                <InfoChip label="Platform"  value={item.platform}                   accent />
                <InfoChip label="Genre"     value={item.genre}                      />
              </>}
              {item.type === 'MOVIE' && <>
                <InfoChip label="Director" value={item.director}                    accent />
                <InfoChip label="Duration" value={`${item.duration} min`}           />
                <InfoChip label="Studio"   value={item.studio}                      accent />
                <InfoChip label="Language" value={item.language}                    />
              </>}
              {item.type === 'TVSHOW' && <>
                <InfoChip label="Network"    value={item.network}                   accent />
                <InfoChip label="Seasons"    value={item.seasons}                   />
                <InfoChip label="Episodes"   value={item.episodes}                  accent />
                <InfoChip label="Status"     value={item.status}                    />
                <InfoChip label="Show Runner"value={item.showRunner}                />
              </>}
              {item.type === 'PODCAST' && <>
                <InfoChip label="Host"     value={item.host}                        accent />
                <InfoChip label="Network"  value={item.network}                     />
                <InfoChip label="Episodes" value={item.episodes}                    accent />
                <InfoChip label="Avg Len"  value={`${item.avgDuration} min`}        />
                <InfoChip label="Category" value={item.category}                    />
              </>}
            </div>
          </section>

          {/* System Requirements (Games only) */}
          {item.type === 'GAME' && item.sysreq && (
            <section className="detail__section">
              <h2 className="detail__section-title">System Requirements</h2>
              <div className="sysreq">
                <div className="sysreq__col">
                  <div className="sysreq__label">Minimum</div>
                  <div className="sysreq__row"><span>RAM</span><strong>{item.sysreq.minRAM} GB</strong></div>
                  <div className="sysreq__row"><span>Storage</span><strong>{item.sysreq.minStorage} GB</strong></div>
                </div>
                <div className="sysreq__divider" />
                <div className="sysreq__col">
                  <div className="sysreq__label">Recommended</div>
                  <div className="sysreq__row"><span>RAM</span><strong>{item.sysreq.recRAM} GB</strong></div>
                  <div className="sysreq__row"><span>Storage</span><strong>{item.sysreq.recStorage} GB</strong></div>
                </div>
              </div>
            </section>
          )}

        </div>

        {/* Sidebar */}
        <aside className="detail__sidebar">
          {/* Score breakdown placeholder */}
          {item.avgScore > 0 && (
            <div className="detail__score-card glass">
              <div className="detail__score-big">{item.avgScore.toFixed(1)}</div>
              <div className="detail__score-sub">Average Score</div>
              <ScoreBar score={item.avgScore} source="Aggregated" />
            </div>
          )}

          {/* Poster */}
          {item.posterURL && (
            <div className="detail__poster">
              <img src={item.posterURL} alt={item.title} />
            </div>
          )}
        </aside>
      </div>
    </div>
  );
}
