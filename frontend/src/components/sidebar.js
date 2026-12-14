import { runTask, fetchKruskalVisualization } from '../api/graphApi.js';
import { TASKS_CONFIG } from '../utils/constants.js';
import { highlight, applyVisualizationStep } from './canvas.js';


let currentTaskKey = null;

const toArray = (v) => (Array.isArray(v) ? v : v == null ? [] : [v]);

const HIGHLIGHT_BUILDERS = {
    getMinimumSpanningTree: (result) => ({
        nodes: [...new Set(result.flatMap(({ from, to }) => [from, to]))],
        edges: result,
    }),

    getOutVertices: (result) => ({
        nodes: toArray(result),
        edges: [],
    }),

    getNonNeighbors: (result) => ({
        nodes: toArray(result),
        edges: [],
    }),

    getCenter: (result) => ({
        nodes: toArray(result),
        edges: [],
    }),

    getFundamentalCycles: buildFromCycles,
    getAllNegativeCycles: buildFromCycles,
};

function buildFromCycles(cycles) {
    const nodes = new Set();
    const edges = [];
    for (const cycle of cycles) {
        if (!Array.isArray(cycle) || cycle.length < 2) continue;
        for (const node of cycle) nodes.add(node);
        for (let i = 0; i < cycle.length - 1; i++) {
            edges.push({ from: cycle[i], to: cycle[i + 1] });
        }
    }
    return { nodes: [...nodes], edges };
}

// Инициализируем боковую панельку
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

    ensureVizContainer();
}

// Клик по кнопке задачи
function handleTaskClick(e) {
    if (!e.target.classList.contains('btn-task')) return;
    
    currentTaskKey = e.target.dataset.task;
    const config = TASKS_CONFIG[currentTaskKey];
    
    document.getElementById('modal-title').textContent = config.title;
    document.getElementById('modal-output-area').classList.add('hidden');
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
        hidePlayer();
        highlight();
        outputArea.classList.remove('hidden');

        const result = await runTask(currentTaskKey, params);
        console.log('Ответ сервера:', currentTaskKey, result);

        outputText.textContent = formatResult(currentTaskKey, result);

        const build = HIGHLIGHT_BUILDERS[currentTaskKey];
        if (build && Array.isArray(result)) {
            const { nodes, edges } = build(result);
            highlight(nodes, edges);
        }
    } catch (error) {
        outputText.textContent = `Ошибка: ${error.message}`;
    }
}

function closeModal() {
    document.getElementById('modal').classList.add('hidden');
}

// Форматируем полученный ответ
function formatResult(taskName, result) {
    if (result === null || result === undefined) return "Нет данных";

    switch (taskName) {
        case 'getOutVertices':
        case 'getNonNeighbors':
        case 'getCenter':
            if (Array.isArray(result) && result.length > 0) {
                return result.join(", ");
            }
            return "Список пуст.";

        case 'getMinimumSpanningTree':
            if (result.length === 0) return "Граф из одной вершины без рёбер.";
            let mstText = "Каркас минимального веса:\n";
            let totalWeight = 0;
            result.forEach(edge => {
                mstText += `${edge.from} - ${edge.to} (вес: ${edge.weight})\n`;
                totalWeight += edge.weight;
            });
            mstText += `\nОбщий вес каркаса: ${totalWeight}`;
            return mstText;

        case 'getFundamentalCycles':
        case 'getAllNegativeCycles':
            if (result.length === 0) return "Циклы отсутствуют.";
            return result.map(cycle => cycle.join(" - ")).join("\n");

        case 'getAllShortestPaths':
            if (!result || !result.names || !result.paths)
                return "Некорректный ответ от сервера.";
            
            const names = result.names;
            const paths = result.paths;
            let maxWidth = 5;

            // 1. Вычисляем максимальную ширину для ровных столбцов
            names.forEach(n => { if (n.length > maxWidth) maxWidth = n.length; });
            
            const formattedPaths = paths.map(row => 
                row.map(val => {
                    const str = val === 'INF' ? 'INF' : Number(val).toFixed(2);
                    if (str.length > maxWidth) maxWidth = str.length;
                    return str;
                })
            );

            let matrixText = "";
            
            // 2. Формируем шапку таблицы
            let header = "".padStart(maxWidth) + " |";
            names.forEach(n => { header += " " + n.padStart(maxWidth); });
            matrixText += header + "\n";
            matrixText += "-".repeat(header.length) + "\n";

            // 3. Формируем строки матрицы
            for (let i = 0; i < names.length; i++) {
                let rowStr = names[i].padStart(maxWidth) + " |";
                for (let j = 0; j < formattedPaths[i].length; j++) {
                    rowStr += " " + formattedPaths[i][j].padStart(maxWidth);
                }
                matrixText += rowStr + "\n";
            }

            return matrixText;

        default:
            return String(result);
    }
}

let vizSteps = [];
let vizIndex = 0;
let vizTimer = null;
let vizPlayerEl = null;

function ensureVizContainer() {
    if (document.getElementById('viz-container')) return;
    const anchor = document.getElementById('tasks-container');
    if (!anchor || !anchor.parentElement) {
        console.warn('viz: нет #tasks-container');
        return;
    }

    const container = document.createElement('div');
    container.id = 'viz-container';
    container.className = 'viz-container';

    const btn = document.createElement('button');
    btn.className = 'btn btn-viz';
    btn.textContent = 'Пошаговая визуализация Краскала';
    btn.addEventListener('click', startKruskalVisualization);
    container.appendChild(btn);

    anchor.parentElement.insertBefore(container, anchor.nextSibling);
}

async function startKruskalVisualization() {
    try {
        const data = await fetchKruskalVisualization();
        const steps = data?.steps;
        if (!Array.isArray(steps) || steps.length === 0) {
            alert('Сервер не вернул шаги визуализации');
            return;
        }
        vizSteps = steps;
        vizIndex = 0;
        showPlayer();
        applyVisualizationStep(vizSteps[0]);
    } catch (error) {
        alert('Ошибка визуализации: ' + error.message);
    }
}

function ensurePlayer() {
    if (vizPlayerEl) return vizPlayerEl;
    injectVizStyles();

    const el = document.createElement('div');
    el.className = 'viz-player hidden';
    el.innerHTML = `
        <div class="viz-message"></div>
        <div class="viz-controls">
            <button class="btn" data-action="prev"   title="Предыдущий шаг">\<\<</button>
            <button class="btn" data-action="play"   title="Воспроизведение">▶</button>
            <button class="btn" data-action="next"   title="Следующий шаг">\>\></button>
            <span class="viz-progress"></span>
            <button class="btn" data-action="close"  title="Закрыть">✕</button>
        </div>
    `;
    el.addEventListener('click', onPlayerClick);
    document.body.appendChild(el);
    vizPlayerEl = el;
    return el;
}

function showPlayer() {
    ensurePlayer().classList.remove('hidden');
    updatePlayerUI();
}

function hidePlayer() {
    if (!vizPlayerEl || vizPlayerEl.classList.contains('hidden')) return;
    stopPlayback();
    vizPlayerEl.classList.add('hidden');
    vizSteps = [];
    vizIndex = 0;
    highlight();
}

function onPlayerClick(e) {
    const action = e.target.dataset.action;
    if (!action) return;
    if (action === 'prev') goToStep(vizIndex - 1);
    else if (action === 'next') goToStep(vizIndex + 1);
    else if (action === 'play') togglePlayback();
    else if (action === 'close') hidePlayer();
}

function goToStep(index) {
    if (index < 0 || index >= vizSteps.length) return;
    vizIndex = index;
    applyVisualizationStep(vizSteps[index]);
    updatePlayerUI();
}

function togglePlayback() {
    if (vizTimer) { stopPlayback(); return; }
    if (vizIndex >= vizSteps.length - 1) goToStep(0);
    vizTimer = setInterval(() => {
        if (vizIndex >= vizSteps.length - 1) { stopPlayback(); return; }
        goToStep(vizIndex + 1);
    }, 1200);
    updatePlayerUI();
}

function stopPlayback() {
    if (vizTimer) { clearInterval(vizTimer); vizTimer = null; }
    updatePlayerUI();
}

function updatePlayerUI() {
    if (!vizPlayerEl) return;
    const step = vizSteps[vizIndex];
    vizPlayerEl.querySelector('.viz-message').textContent = step?.message ?? '';
    vizPlayerEl.querySelector('.viz-progress').textContent =
        vizSteps.length ? `Шаг ${vizIndex + 1} / ${vizSteps.length}` : '';

    const playBtn = vizPlayerEl.querySelector('[data-action="play"]');
    if (playBtn) playBtn.textContent = vizTimer ? '⏸' : '▶';

    const prevBtn = vizPlayerEl.querySelector('[data-action="prev"]');
    const nextBtn = vizPlayerEl.querySelector('[data-action="next"]');
    if (prevBtn) prevBtn.disabled = vizIndex === 0;
    if (nextBtn) nextBtn.disabled = vizIndex >= vizSteps.length - 1;
}

function injectVizStyles() {
    if (document.getElementById('viz-styles')) return;
    const style = document.createElement('style');
    style.id = 'viz-styles';
    style.textContent = `
        .viz-player {
            position: fixed; bottom: 20px; left: 50%;
            transform: translateX(-50%);
            background: #fff; border: 1px solid #ddd; border-radius: 8px;
            padding: 12px 16px; box-shadow: 0 4px 16px rgba(0,0,0,0.15);
            z-index: 1000; min-width: 380px; max-width: 80vw;
        }
        .viz-player.hidden { display: none; }
        .viz-message { margin-bottom: 10px; font-size: 14px; color: #222; min-height: 1.4em; }
        .viz-controls { display: flex; gap: 8px; align-items: center; }
        .viz-controls .btn:disabled { opacity: 0.4; cursor: not-allowed; }
        .viz-progress { margin-left: auto; font-size: 12px; color: #666; }
    `;
    document.head.appendChild(style);
}
