import { getCollection } from 'astro:content';

type Categoria = 'treinos' | 'alimentacao' | 'suplementos';

/** Um post fica visível a partir das 6h (Brasília) do dia do pubDate. */
const AGORA = process.env.SIMULAR_DATA ? new Date(process.env.SIMULAR_DATA) : new Date(); // SIMULAR_DATA: só para testes
export const jaPublicado = (pubDate: Date, agora = AGORA) =>
  pubDate.valueOf() + 9 * 60 * 60 * 1000 <= agora.valueOf();

/** Posts já publicados, do mais novo para o mais antigo. Use sempre isto no lugar de getCollection. */
export async function getPosts(...categorias: Categoria[]) {
  const listas = await Promise.all(categorias.map((c) => getCollection(c, ({ data }) => jaPublicado(data.pubDate))));
  return listas.flat().sort((a, b) => b.data.pubDate.valueOf() - a.data.pubDate.valueOf());
}
