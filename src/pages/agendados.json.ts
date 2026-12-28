import { getCollection } from 'astro:content';
import { jaPublicado } from '../lib/posts';

// Lista só as DATAS dos posts que ainda estão escondidos neste build (sem títulos nem endereços).
// A função agendada do Netlify lê este arquivo para saber se já passou a hora de algum post sair.
export async function GET() {
  const todos = (await Promise.all(['treinos', 'alimentacao', 'suplementos'].map((c) => getCollection(c as 'treinos')))).flat();
  const agendados = todos
    .filter((p) => !jaPublicado(p.data.pubDate))
    .map((p) => p.data.pubDate.toISOString().slice(0, 10))
    .sort();
  return new Response(JSON.stringify({ agendados }), { headers: { 'Content-Type': 'application/json' } });
}
