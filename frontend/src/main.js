import './styles/variables.css';
import './styles/style.css';

import { initCanvas, setGraphData } from './components/canvas.js';
import { fetchGraph } from './api/graphApi.js';

document.addEventListener('DOMContentLoaded', async () => {
    console.log('Graph Visualizer запущен');

    initCanvas();

    try {
        console.log('Запрос графа к серверу...');
        const graphData = await fetchGraph();
        setGraphData(graphData);
    } catch (error) {
        console.error('Не удалось загрузить граф:', error);
    }
});
