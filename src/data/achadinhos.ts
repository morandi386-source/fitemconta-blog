// Produtos de afiliado (Mercado Livre) usados na coluna lateral dos posts.
// Só entram links reais gerados no perfil de afiliado. Para incluir um produto novo, acrescente uma linha.
export type Produto = { nome: string; link: string; imagem?: string; icone: string; categorias: string[] };

export const produtos: Produto[] = [
  { nome: 'Kit com 5 elásticos de resistência', link: 'https://meli.la/2XLRdnr', imagem: '/img/achados/faixa_elastica.jpg', icone: 'ti-activity', categorias: ['treinos'] },
  { nome: 'Halteres ajustáveis, 15 kg', link: 'https://meli.la/1Z7pEMB', imagem: 'https://http2.mlstatic.com/D_NQ_NP_731781-MLA99488412046_112025-O.webp', icone: 'ti-barbell', categorias: ['treinos'] },
  { nome: 'Kit de caneleiras de peso: 0,5 kg, 1 kg e 2 kg', link: 'https://meli.la/12kFaJT', imagem: 'https://http2.mlstatic.com/D_NQ_NP_990070-MLA99502405000_112025-O.webp', icone: 'ti-barbell', categorias: ['treinos'] },
  { nome: 'Tapete de yoga em EVA', link: 'https://meli.la/1vN8zcE', imagem: '/img/achados/tapete.jpg', icone: 'ti-yoga', categorias: ['treinos'] },
  { nome: 'Tênis de corrida Fila Progress Lite', link: 'https://meli.la/1XpCm7z', imagem: 'https://http2.mlstatic.com/D_NQ_NP_918034-MLA115589511509_082026-O-tenis-masculino-esportivo-fila-progress-lite-treino-academia.webp', icone: 'ti-run', categorias: ['treinos', 'alimentacao', 'suplementos'] },
  { nome: 'Kit com 10 potes de vidro de 640 ml, com tampa', link: 'https://meli.la/1Rp3JEB', imagem: 'https://http2.mlstatic.com/D_NQ_NP_628438-MLA116953128816_092026-O.webp', icone: 'ti-bowl', categorias: ['alimentacao'] },
  { nome: 'Balança digital de cozinha, até 10 kg', link: 'https://meli.la/2GY3Lba', imagem: 'https://http2.mlstatic.com/D_NQ_NP_903976-MLA109751277529_032026-O.webp', icone: 'ti-scale', categorias: ['alimentacao'] },
  { nome: 'Whey protein concentrado Dux, 900 g', link: 'https://meli.la/1CJ9w7t', imagem: 'https://http2.mlstatic.com/D_NQ_NP_654188-MLA99851239987_112025-O.webp', icone: 'ti-flask', categorias: ['suplementos'] },
  { nome: 'Coqueteleira shaker de 600 ml, sem BPA', link: 'https://meli.la/1Ahe3tf', imagem: 'https://http2.mlstatic.com/D_NQ_NP_925399-MLA113613466361_062026-O.webp', icone: 'ti-bottle', categorias: ['suplementos'] },
];
