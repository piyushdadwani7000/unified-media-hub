export async function fetchMedia() {
  const res = await fetch('/api/media');
  if (!res.ok) {
    if (res.status === 404) return [];
    throw new Error('Failed to fetch media');
  }
  return res.json();
}

export async function fetchMediaById(id) {
  const res = await fetch(`/api/media/${id}`);
  if (!res.ok) throw new Error('Failed to fetch media detail');
  return res.json();
}

export async function fetchMediaByType(type) {
  const res = await fetch(`/api/media/type/${type}`);
  if (!res.ok) {
    if (res.status === 404) return [];
    throw new Error(`Failed to fetch media of type ${type}`);
  }
  return res.json();
}
