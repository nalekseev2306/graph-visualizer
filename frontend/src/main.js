import './styles/variables.css';
import './styles/style.css';

import { initCanvas, setGraphData } from './components/canvas.js';
import {
    fetchTestGraph, fetchGraph,
    parseGraphFromText, uploadGraphFile } from './api/graphApi.js';


document.addEventListener('DOMContentLoaded', async () => {
    console.log('Graph Visualizer запущен');
    initCanvas();

    const btnRender = document.getElementById('btn-render');
    const graphEditor = document.getElementById('graphEditor');

    btnRender?.addEventListener('click', async () => {
        const content = graphEditor.value.trim();
        if (!content) {
            alert('Введите описание графа');
            return;
        }

        try {
            const result = await parseGraphFromText(content);
            console.log('Граф загружен:', result);
            const graphData = await fetchGraph();
            setGraphData(graphData);
        } catch (error) {
            alert('Ошибка: ' + error.message);
        }
    });

    const btnLoadFile = document.getElementById('btn-load-file');
    const fileInput = document.getElementById('file-input');

    btnLoadFile?.addEventListener('click', () => {
        fileInput.click();
    });

    fileInput?.addEventListener('change', async (e) => {
        const file = e.target.files[0];
        if (!file) return;

        try {
            const result = await uploadGraphFile(file);
            console.log('Файл загружен:', result);
            
            const graphData = await fetchGraph();
            setGraphData(graphData);
        } catch (error) {
            alert('Ошибка загрузки файла: ' + error.message);
        }
        
        e.target.value = '';
    }); 

    try {
        console.log('Запрос к тестовому графу');
        const graphData = await fetchTestGraph();
        setGraphData(graphData);
    } catch (error) {
        console.error('Не удалось загрузить тестовый граф:', error);
    }
});
