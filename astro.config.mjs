import { defineConfig } from 'astro/config';
import sitemap from '@astrojs/sitemap';

export default defineConfig({
  // Trocar quando o domínio próprio for comprado
  site: 'https://fitemconta-blog.netlify.app',
  integrations: [sitemap()],
});
