// Roda sozinha no Netlify (a cada 30 min, das 6h às 13h30 de Brasília).
// Se algum post agendado já passou do horário de sair (6h de Brasília do dia, igual ao site) e o site no ar
// ainda o esconde, pede um novo build. Se não há nada vencido, não faz nada e não gasta crédito.
const SITE = process.env.SITE_URL || 'https://fitemconta.com';
const NOVE_HORAS = 9 * 60 * 60 * 1000; // mesmo cálculo de src/lib/posts.ts

export function vencidos(datas, agora = Date.now()) {
  return datas.filter((d) => Date.parse(d) + NOVE_HORAS <= agora);
}

export default async () => {
  const resp = await fetch(`${SITE}/agendados.json?t=${Date.now()}`, { headers: { 'Cache-Control': 'no-cache' } });
  if (!resp.ok) { console.log(`Não consegui ler agendados.json (${resp.status})`); return; }
  const { agendados = [] } = await resp.json();
  const prontos = vencidos(agendados);
  if (prontos.length === 0) { console.log(`Nada vencido. Agendados: ${agendados.join(', ') || 'nenhum'}`); return; }
  const hook = process.env.BUILD_HOOK_URL;
  if (!hook) { console.log(`Há post vencido (${prontos.join(', ')}), mas falta BUILD_HOOK_URL no Netlify.`); return; }
  const r = await fetch(hook, { method: 'POST', body: JSON.stringify({ trigger_title: `Publicar post agendado de ${prontos[0]}` }) });
  console.log(`Build pedido para publicar ${prontos.join(', ')} (resposta ${r.status})`);
};

export const config = { schedule: '*/30 9-16 * * *' };
