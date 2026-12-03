import { runTask } from '../api/graphApi.js';


// Конфигурация всех задач
const TASKS_CONFIG = {
    getOutVertices: { 
        title: "Исходящие вершины", 
        inputs: [{ id: "name", label: "Имя вершины", type: "text" }] 
    },
    getNonNeighbors: { 
        title: "Несмежные вершины", 
        inputs: [{ id: "name", label: "Имя вершины", type: "text" }] 
    },
    getCenter: { 
        title: "Центр графа", 
        inputs: [] 
    },
    getFundamentalCycles: { 
        title: "Фундаментальные циклы", 
        inputs: [] 
    },
    getMinimumSpanningTree: { 
        title: "Минимальное остовное дерево", 
        inputs: [] 
    },
    getAllShortestPaths: { 
        title: "Кратчайшие пути между всеми парами вершин", 
        inputs: [] 
    },
    hasPathWithinLength: { 
        title: "Путь в пределах длины", 
        inputs: [
            { id: "start", label: "Начало", type: "text" },
            { id: "end", label: "Конец", type: "text" },
            { id: "L", label: "Макс. длина (L)", type: "number" }
        ] 
    },
    getAllNegativeCycles: { 
        title: "Отрицательные циклы", 
        inputs: [] 
    },
    getMaxFlow: { 
        title: "Максимальный поток", 
        inputs: [
            { id: "source", label: "Исток", type: "text" },
            { id: "sink", label: "Сток", type: "text" }
        ] 
    },
};

let currentTaskKey = null;

export function initSidebar() {
    const tasksContainer = document.getElementById('tasks-container');
    if (!tasksContainer) return;

    // 1. Генерируем кнопки
    tasksContainer.innerHTML = '';
    Object.entries(TASKS_CONFIG).forEach(([key, config]) => {
        const btn = document.createElement('button');
        btn.className = 'btn btn-task';
        btn.textContent = config.title;
        btn.dataset.task = key;
        tasksContainer.appendChild(btn);
    });

    // 2. Обработчик клика по кнопкам
    tasksContainer.addEventListener('click', handleTaskClick);

    // 3. Обработчики модального окна
    document.getElementById('modal-submit')?.addEventListener('click', handleTaskSubmit);
    document.getElementById('modal-close')?.addEventListener('click', closeModal);
    document.getElementById('modal-ok')?.addEventListener('click', closeModal);
}

// Клик по кнопке задачи
function handleTaskClick(e) {
    if (!e.target.classList.contains('btn-task')) return;
    
    currentTaskKey = e.target.dataset.task;
    const config = TASKS_CONFIG[currentTaskKey];
    
    document.getElementById('modal-title').textContent = config.title;
    document.getElementById('modal-output-area').classList.add('hidden');
    document.getElementById('modal-ok').classList.add('hidden');
    document.getElementById('modal-submit').classList.remove('hidden');
    
    // Генерация полей ввода
    const inputArea = document.getElementById('modal-input-area');
    inputArea.innerHTML = '';
    inputArea.classList.remove('hidden');
    
    if (config.inputs.length === 0) {
        inputArea.innerHTML = '<p>Дополнительные данные не требуются.</p>';
    } else {
        config.inputs.forEach(input => {
            const group = document.createElement('div');
            group.className = 'input-group';
            
            const label = document.createElement('label');
            label.textContent = input.label;
            label.htmlFor = `task-input-${input.id}`;
            
            const field =
                document.createElement(input.type === 'textarea' ? 'textarea' : 'input');
            field.id = `task-input-${input.id}`;
            field.type = input.type;
            field.dataset.paramId = input.id;
            field.className = 'task-input-field';
            
            group.appendChild(label);
            group.appendChild(field);
            inputArea.appendChild(group);
        });
    }
    
    document.getElementById('modal').classList.remove('hidden');
}

// Отправка задачи на сервер
async function handleTaskSubmit() {
    const config = TASKS_CONFIG[currentTaskKey];
    const params = {};
    
    config.inputs.forEach(input => {
        const el = document.getElementById(`task-input-${input.id}`);
        params[input.id] = input.type === 'number' ? parseFloat(el.value) : el.value;
    });

    const outputArea = document.getElementById('modal-output-area');
    const outputText = document.getElementById('modal-output-text');
    
    try {
        outputText.textContent = "Выполняется...";
        outputArea.classList.remove('hidden');
        document.getElementById('modal-submit').classList.add('hidden');
        
        const result = await runTask(currentTaskKey, params);
        
        outputText.textContent = typeof result === 'object' 
            ? JSON.stringify(result, null, 2) 
            : String(result);
        
        document.getElementById('modal-ok').classList.remove('hidden');
        
    } catch (error) {
        outputText.textContent = `Ошибка: ${error.message}`;
        document.getElementById('modal-ok').classList.remove('hidden');
    }
}

function closeModal() {
    document.getElementById('modal').classList.add('hidden');
}
