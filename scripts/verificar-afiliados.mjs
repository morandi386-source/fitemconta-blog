// Aviso (não derruba o build): link de afiliado repetido em mais de um post.
// Regra do Rodrigo (28/12/2026): cada página nova usa links de afiliado diferentes.
import { readdirSync, readFileSync, statSync } from 'node:fs';
import { join } from 'node:path';

const raiz = 'src/content';
const usos = new Map();
for (const pasta of readdirSync(raiz)) {
  const dir = join(raiz, pasta);
  if (!statSync(dir).isDirectory()) continue;
  for (const arq of readdirSync(dir).filter((f) => f.endsWith('.md'))) {
    const topo = readFileSync(join(dir, arq), 'utf8').split('---')[1] ?? '';
    for (const m of topo.matchAll(/link:\s*"?(https?:\/\/[^\s"]+)"?/g)) {
      const l = usos.get(m[1]) ?? [];
      l.push(`${pasta}/${arq}`);
      usos.set(m[1], l);
    }
  }
}
const repetidos = [...usos].filter(([, p]) => new Set(p).size > 1);
if (repetidos.length) {
  console.warn('\n[afiliados] ATENÇÃO: link repetido em mais de um post (regra: cada página usa links diferentes):');
  for (const [l, p] of repetidos) console.warn(`  ${l}\n    -> ${[...new Set(p)].join(', ')}`);
  console.warn('  Para o próximo post, gere links novos no perfil de afiliado e acrescente em src/data/achadinhos.ts.\n');
} else {
  console.log('[afiliados] ok: nenhum link repetido entre posts.');
}
