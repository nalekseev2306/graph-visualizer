import { defineConfig } from 'vite';
import { spawn } from 'child_process';
import path from 'path';


let backendProcess = null;

function startBackend() {
  const exePath = path.resolve(__dirname, '../backend/build/Debug/graph_server.exe');
  backendProcess = spawn(exePath, [], {
    cwd: path.dirname(exePath),
    stdio: 'inherit',
  });
  backendProcess.on('error', (err) => {
    console.error('[backend] Не удалось запустить сервер:', err.message);
  });
}

function stopBackend() {
  if (backendProcess) {
    backendProcess.kill();
    backendProcess = null;
  }
}

export default defineConfig({
  server: {
    port: 3000,
    proxy: {
      '/api': {
        target: 'http://localhost:8080',
        changeOrigin: true,
      },
    },
  },

  plugins: [
    {
      name: 'start-backend',
      configureServer(server) {
        startBackend();
        server.httpServer?.on('close', stopBackend);
        process.on('SIGINT', () => { stopBackend(); process.exit(); });
        process.on('SIGTERM', () => { stopBackend(); process.exit(); });
      },
    },
  ],
});
