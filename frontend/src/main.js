import './styles/variables.css';
import './styles/style.css';

import { TEST_GRAPH_CONTENT } from './utils/constants.js';
import { initCanvas, setGraphData } from './components/canvas.js';
import { initSidebar } from './components/sidebar.js';
import {
    fetchTestGraph, fetchGraph,
    parseGraphFromText, uploadGraphFile
} from './api/graphApi.js';


document.addEventListener('DOMContentLoaded', async () => {
    initCanvas();
    initSidebar();

    const btnRender = document.getElementById('btn-render');
    const graphEditor = document.getElementById('graphEditor');

    btnRender?.addEventListener('click', async () => {
        const content = graphEditor.value.trim();
        if (!content) {
            alert('Введите описание графа');
            return;
        }
        try {
            await parseGraphFromText(content);
            const graphData = await fetchGraph();
            setGraphData(graphData);
        } catch (error) {
            alert('Ошибка: ' + error.message);
        }
    });

    const btnLoadFile = document.getElementById('btn-load-file');
    const fileInput = document.getElementById('file-input');

    btnLoadFile?.addEventListener('click', () => fileInput.click());

    fileInput?.addEventListener('change', async (e) => {
        const file = e.target.files[0];
        if (!file) return;
        try {
            const textContent = await file.text();
            await uploadGraphFile(file);
            graphEditor.value = textContent;

            const graphData = await fetchGraph();
            setGraphData(graphData);
        } catch (error) {
            alert('Ошибка загрузки файла: ' + error.message);
        }
        e.target.value = '';
    });

    try {
        const graphData = await fetchTestGraph();
        setGraphData(graphData);
        graphEditor.value = TEST_GRAPH_CONTENT;
    } catch (error) {
        console.error('Не удалось загрузить тестовый граф:', error);
    }
});
