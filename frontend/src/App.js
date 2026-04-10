import React, { useState } from 'react';
import { BrowserRouter, Routes, Route } from 'react-router-dom';
import NavBar      from './components/NavBar';
import Footer      from './components/Footer';
import Home        from './pages/Home';
import MediaDetail from './pages/MediaDetail';
import CategoryPage from './pages/CategoryPage';

export default function App() {
  const [searchQuery, setSearchQuery] = useState('');

  return (
    <BrowserRouter>
      <NavBar onSearch={q => { setSearchQuery(q); window.scrollTo(0, 0); }} />

      <main>
        <Routes>
          <Route path="/"         element={<Home searchQuery={searchQuery} />} />
          <Route path="/media/:id" element={<MediaDetail />} />
          <Route path="/movies"   element={<CategoryPage type="MOVIE"   />} />
          <Route path="/tv"       element={<CategoryPage type="TVSHOW"  />} />
          <Route path="/games"    element={<CategoryPage type="GAME"    />} />
          <Route path="/podcasts" element={<CategoryPage type="PODCAST" />} />
        </Routes>
      </main>

      <Footer />
    </BrowserRouter>
  );
}
