/**
 * Minimal server endpoint to generate AI answers.
 * Requirements:
 * - Node 18+ recommended (has global fetch), or use node-fetch for older Node.
 * - Install: npm i express cors express-rate-limit dotenv
 *
 * Usage:
 * - Create a .env file with OPENAI_API_KEY=sk-...
 * - Run: node server.js
 *
 * The endpoint:
 * POST /api/generate
 * body: { prompt: "..." }
 * returns: { answer: "generated text" }
 */

import express from "express";
import cors from "cors";
import rateLimit from "express-rate-limit";
import { fileURLToPath } from "url";
import { dirname, join } from "path";
import dotenv from "dotenv";

dotenv.config();

const __filename = fileURLToPath(import.meta.url);
const __dirname = dirname(__filename);

const app = express();
const PORT = process.env.PORT || 3000;

app.use(cors());
app.use(express.json());

// Rate limiting
const limiter = rateLimit({
  windowMs: 15 * 60 * 1000,
  max: 100,
  message: "Too many requests from this IP, please try again later."
});

app.use("/api/", limiter);

// Serve static files from current directory
app.use(express.static(__dirname));

// Root route - serve index.html
app.get("/", (req, res) => {
  res.sendFile(join(__dirname, "index.html"));
});

// Favicon route - prevent 404 error
app.get('/favicon.ico', (req, res) => {
  res.status(204).end();
});

// Test endpoint to list available models
app.get('/api/models', async (req, res) => {
  try {
    const apiKey = process.env.GEMINI_API_KEY;
    if (!apiKey) {
      return res.status(500).json({ error: 'API key not configured' });
    }

    const response = await fetch('https://generativelanguage.googleapis.com/v1beta/models?key=' + apiKey);
    const data = await response.json();
    res.json(data);
  } catch (error) {
    res.status(500).json({ error: error.message });
  }
});

// API route for generating AI answer
app.post('/api/generate', async (req, res) => {
  const { prompt } = req.body;

  if (!prompt || !prompt.trim()) {
    return res.status(400).json({ error: 'Prompt is required' });
  }

  // Try multiple models as fallback
  const models = [
    'gemini-2.5-flash',
    'gemini-2.5-pro',
    'gemini-2.0-flash',
    'gemini-pro'
  ];

  for (const model of models) {
    const MAX_RETRIES = 2;
    
    for (let attempt = 1; attempt <= MAX_RETRIES; attempt++) {
      try {
        const apiKey = process.env.GEMINI_API_KEY;
        if (!apiKey) {
          return res.status(500).json({ error: 'API key not configured' });
        }

        console.log(`[${model}] Attempt ${attempt}/${MAX_RETRIES}...`);

        const response = await fetch(`https://generativelanguage.googleapis.com/v1beta/models/${model}:generateContent?key=${apiKey}`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            contents: [{
              parts: [{ text: prompt }]
            }],
            generationConfig: {
              temperature: 0.7,
              maxOutputTokens: 500,
              topP: 0.9,
              topK: 40
            }
          }),
          timeout: 30000
        });

        console.log(`[${model}] Status: ${response.status}`);

        if (!response.ok) {
          const error = await response.json().catch(() => ({}));
          console.error(`[${model}] Error:`, error.error?.message || error);
          
          if (response.status === 429) {
            console.log(`[${model}] Rate limited, waiting...`);
            await new Promise(resolve => setTimeout(resolve, 2000));
            continue;
          }
          break; // Try next model
        }

        const data = await response.json();
        console.log(`[${model}] Response:`, JSON.stringify(data, null, 2));

        let answer = '';
        if (data.candidates?.[0]?.content?.parts?.[0]?.text) {
          answer = data.candidates[0].content.parts[0].text.trim();
        }

        if (answer && answer.length > 0) {
          console.log(`✅ Success with ${model}. Length: ${answer.length}`);
          return res.json({ answer });
        }

        console.warn(`[${model}] Empty response, trying next...`);
        break; // Try next model
        
      } catch (error) {
        console.error(`[${model}] Error:`, error.message);
        if (attempt < MAX_RETRIES) {
          await new Promise(resolve => setTimeout(resolve, 1000));
        }
      }
    }
  }

  // All models failed
  console.error('❌ All models failed');
  res.status(503).json({ 
    error: 'All AI models unavailable. Check API key, quota, or try again later.' 
  });
});

app.listen(PORT, () => {
  console.log(`AI proxy running on http://localhost:${PORT}`);
});