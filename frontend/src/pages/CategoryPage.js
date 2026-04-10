import React from 'react';
import { useMedia } from '../hooks/useMedia';
import MediaCard from '../components/MediaCard';
import './CategoryPage.css';

const META = {
  GAME:    { icon: '🎮', label: 'Games',    color: '#6366F1', desc: 'Interactive experiences rated by community and critics.' },
  MOVIE:   { icon: '🎬', label: 'Movies',   color: '#FE7E4F', desc: 'Curated cinema from blockbusters to indie gems.' },
  TVSHOW:  { icon: '📺', label: 'TV Shows', color: '#34D399', desc: 'From prestige drama to binge-worthy series.' },
  PODCAST: { icon: '🎙️', label: 'Podcasts', color: '#FBBF24', desc: 'Long-form conversations and audio stories.' },
};

export default function CategoryPage({ type }) {
  const { media, loading, error } = useMedia(type);
  const meta = META[type] || META.MOVIE;

  return (
    <div className="category-page">
      {/* Category header */}
      <header className="category-page__header animate-fade-up">
        <div className="category-page__icon" style={{ background: `${meta.color}18`, color: meta.color }}>
          {meta.icon}
        </div>
        <div>
          <h1 className="category-page__title">{meta.label}</h1>
          <p className="category-page__desc">{meta.desc}</p>
        </div>
        <span className="category-page__count" style={{ color: meta.color }}>
          {loading ? '…' : `${media.length} titles`}
        </span>
      </header>

      {error && (
        <div className="category-page__error">
          ⚠ Backend unreachable — start the C++ server on port 8080.
        </div>
      )}

      <div className="home__grid stagger" style={{ maxWidth: 1400, margin: '0 auto', padding: '0 32px 80px' }}>
        {loading
          ? Array.from({ length: 6 }).map((_, i) => (
              <div key={i} className="skeleton" style={{ height: 320, borderRadius: 'var(--radius-lg)' }} />
            ))
          : media.map(item => <MediaCard key={item.id} item={item} />)
        }
        {!loading && media.length === 0 && !error && (
          <p style={{ color: 'var(--text-muted)', padding: '40px 0', gridColumn: '1/-1' }}>
            No {meta.label.toLowerCase()} in the database yet.
          </p>
        )}
      </div>
    </div>
  );
}
