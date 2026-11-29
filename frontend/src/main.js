import './styles/style.css';
import './styles/variables.css';

// import { initCanvas } from './components/canvas.js';
// import { initEditor } from './components/editor.js';
// import { initTasks } from './components/tasks.js';
// import { initModal } from './components/modal.js';

document.addEventListener('DOMContentLoaded', () => {
    console.log('Graph Visualizer запущен');

    // Пока просто убеждаемся, что стили подгрузились
    const canvas = document.getElementById('graphCanvas');
    if (canvas) {
        console.log('Canvas найден:', canvas.width, 'x', canvas.height);
    } else {
        console.warn('Canvas не найден!');
    }

    // initCanvas();
    // initEditor();
    // initTasks();
    // initModal();
});
