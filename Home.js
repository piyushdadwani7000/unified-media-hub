import React, { useMemo } from 'react';
import { useMedia } from '../hooks/useMedia';
import Hero from '../components/Hero';
import MediaCard from '../components/MediaCard';
import './Home.css';

const SECTIONS = [
  { label: '🎮 Games',    type: 'GAME'    },
  { label: '🎬 Movies',   type: 'MOVIE'   },
  { label: '📺 TV Shows', type: 'TVSHOW'  },
  { label: '🎙️ Podcasts', type: 'PODCAST' },
];

function SkeletonCard() {
  return (
    <div className="skeleton-card">
      <div className="skeleton" style={{ aspectRatio: '16/9', borderRadius: 'var(--radius-md)' }} />
      <div style={{ padding: '16px', display: 'flex', flexDirection: 'column', gap: '10px' }}>
        <div className="skeleton" style={{ height: '14px', width: '60%' }} />
        <div className="skeleton" style={{ height: '18px', width: '85%' }} />
        <div className="skeleton" style={{ height: '12px', width: '100%' }} />
        <div className="skeleton" style={{ height: '12px', width: '75%' }} />
      </div>
    </div>
  );
}

export default function Home({ searchQuery }) {
  const { media, loading, error } = useMedia();

  const featured = useMemo(() => {
    if (!media.length) return null;
    return [...media].sort((a, b) => (b.avgScore || 0) - (a.avgScore || 0))[0];
  }, [media]);

  const filtered = useMemo(() => {
    if (!searchQuery) return media;
    const q = searchQuery.toLowerCase();
    return media.filter(m =>
      m.title.toLowerCase().includes(q) ||
      m.synopsis?.toLowerCase().includes(q) ||
      m.type.toLowerCase().includes(q)
    );
  }, [media, searchQuery]);

  if (error) return (
    <div className="error-state">
      <div className="error-state__icon">⚠</div>
      <h2>Backend Unreachable</h2>
      <p>Make sure the C++ server is running on <code>localhost:8080</code></p>
      <p style={{ color: 'var(--text-muted)', fontSize: '13px', marginTop: '8px' }}>{error}</p>
    </div>
  );

  return (
    <div className="home">
      {/* Hero */}
      {!searchQuery && <Hero featured={featured} />}

      {/* Search results */}
      {searchQuery ? (
        <section className="home__section">
          <div className="home__section-header">
            <h2 className="home__section-title">Results for "{searchQuery}"</h2>
            <span className="home__section-count">{filtered.length} titles</span>
          </div>
          <div className="home__grid stagger">
            {filtered.map(item => <MediaCard key={item.id} item={item} />)}
            {!filtered.length && <p className="home__empty">No results found.</p>}
          </div>
        </section>
      ) : (
        /* Category sections */
        SECTIONS.map(({ label, type }) => {
          const items = media.filter(m => m.type === type);
          if (!loading && items.length === 0) return null;
          return (
            <section key={type} className="home__section">
              <div className="home__section-header">
                <h2 className="home__section-title">{label}</h2>
                <span className="home__section-count">{items.length} titles</span>
              </div>
              <div className="home__grid stagger">
                {loading
                  ? Array.from({ length: 4 }).map((_, i) => <SkeletonCard key={i} />)
                  : items.map(item => <MediaCard key={item.id} item={item} />)
                }
              </div>
            </section>
          );
        })
      )}
    </div>
  );
}
