import './styles/variables.css';
import './styles/style.css';

import { TEST_GRAPH_CONTENT } from './utils/constants.js';
import { initCanvas, setGraphData, highlight } from './components/canvas.js';
import { initSidebar } from './components/sidebar.js';
import { 
    fetchTestGraph, fetchGraph, 
    parseGraphFromText, uploadGraphFile 
} from './api/graphApi.js';


document.addEventListener('DOMContentLoaded', async () => {
    console.log('Graph Visualizer запущен');
    
    // 1. Инициализируем Canvas и Sidebar
    initCanvas();
    initSidebar();

    // 2. Логика редактора графа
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
            highlight();
        } catch (error) {
            alert('Ошибка: ' + error.message);
        }
    });

    // 3. Загрузка из файла
    const btnLoadFile = document.getElementById('btn-load-file');
    const fileInput = document.getElementById('file-input');

    btnLoadFile?.addEventListener('click', () => {
        fileInput.click();
    });

    fileInput?.addEventListener('change', async (e) => {
        const file = e.target.files[0];
        if (!file) return;

        try {
            const textContent = await file.text(); 
            const result = await uploadGraphFile(file);
            console.log('Файл загружен:', result);
            
            graphEditor.value = textContent;

            const graphData = await fetchGraph();
            setGraphData(graphData);
            highlight();
        } catch (error) {
            alert('Ошибка загрузки файла: ' + error.message);
        }
        
        e.target.value = '';
    }); 

    // 4. Загрузка тестового графа при старте
    try {
        console.log('Запрос к тестовому графу');
        const graphData = await fetchTestGraph();
        setGraphData(graphData);
        graphEditor.value = TEST_GRAPH_CONTENT; 
    } catch (error) {
        console.error('Не удалось загрузить тестовый граф:', error);
    }
});
