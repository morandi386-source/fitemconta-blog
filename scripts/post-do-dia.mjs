// Diz se há post com data entre a última publicação automática e hoje (horário de Brasília).
import { readdirSync, readFileSync, writeFileSync, existsSync, appendFileSync } from 'node:fs';
const MARCA = '.ultima-publicacao';
const hoje = process.env.HOJE || new Date().toLocaleDateString('en-CA', { timeZone: 'America/Sao_Paulo' });
const ultima = existsSync(MARCA) ? readFileSync(MARCA, 'utf8').trim() : '0000-00-00';
const novos = [];
for (const cat of ['treinos', 'alimentacao', 'suplementos'])
  for (const f of readdirSync(`src/content/${cat}`).filter((f) => f.endsWith('.md'))) {
    const d = readFileSync(`src/content/${cat}/${f}`, 'utf8').match(/^pubDate:\s*["']?(\d{4}-\d{2}-\d{2})/m)?.[1];
    if (d && d > ultima && d <= hoje) novos.push(`${cat}/${f}`);
  }
if (novos.length) writeFileSync(MARCA, hoje + '\n');
console.log(novos.length ? `Publicar: ${novos.join(', ')}` : `Nada para publicar em ${hoje}`);
if (process.env.GITHUB_OUTPUT) appendFileSync(process.env.GITHUB_OUTPUT, `publicar=${novos.length > 0}\n`);
