import { useState, useEffect } from 'react';
import { fetchMedia, fetchMediaByType } from '../utils/api';

export function useMedia(type = null) {
  const [media, setMedia] = useState([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState(null);

  useEffect(() => {
    setLoading(true);
    const fetchFunc = type ? () => fetchMediaByType(type) : fetchMedia;
    
    fetchFunc()
      .then(data => {
        setMedia(data);
        setError(null);
      })
      .catch(err => {
        console.error(err);
        setError(err.message);
      })
      .finally(() => setLoading(false));
  }, [type]);

  return { media, loading, error };
}
