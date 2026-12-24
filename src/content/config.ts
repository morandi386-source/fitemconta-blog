import { defineCollection, z } from 'astro:content';

const postSchema = z.object({
  title: z.string(),
  description: z.string(),
  pubDate: z.date(),
  categoria: z.enum(['treinos', 'alimentacao', 'suplementos']),
  image: z.string().optional(),
  achadinho: z
    .object({
      nome: z.string(),
      imagem: z.string().optional(),
      // Bloqueia links de exemplo: o site nem compila com eles
      link: z.string().url().refine((l) => !l.includes('exemplo'), 'Use o link de afiliado real'),
      icone: z.string().default('ti-shopping-bag'),
    })
    .optional(),
  achadinho2: z
    .object({
      nome: z.string(),
      imagem: z.string().optional(),
      // Bloqueia links de exemplo: o site nem compila com eles
      link: z.string().url().refine((l) => !l.includes('exemplo'), 'Use o link de afiliado real'),
      icone: z.string().default('ti-shopping-bag'),
    })
    .optional(),
  tags: z.array(z.string()).default([]),
});

const treinos = defineCollection({ type: 'content', schema: postSchema });
const alimentacao = defineCollection({ type: 'content', schema: postSchema });
const suplementos = defineCollection({ type: 'content', schema: postSchema });

export const collections = { treinos, alimentacao, suplementos };
