// Проводит тестовый запрос и получаем граф
export async function fetchTestGraph() {
    try {
        const response = await fetch('/api/test-graph');
        
        if (!response.ok) {
            throw new Error(`Ошибка HTTP: ${response.status}`);
        }

        return await response.json();
    } catch (error) {
        console.error('Ошибка при загрузке графа:', error);
        throw error;
    }
}

// Запрос на получение текущего графа
export async function fetchGraph() {
    const response = await fetch('/api/graph');

    if (!response.ok) {
        const error = await response.json();
        throw new Error(error.error || 'Ошибка загрузки графа');
    }

    return await response.json();
}

// Отправить граф из textarea для парсинга
export async function parseGraphFromText(content) {
    const response = await fetch('/api/graph/parse', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ content })
    });
    
    if (!response.ok) {
        const error = await response.json();
        throw new Error(error.error || 'Ошибка парсинга');
    }
    
    return await response.json();
}

// Загрузить граф из файла
export async function uploadGraphFile(file) {
    const content = await file.text();
    
    const response = await fetch('/api/graph/upload', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ content })
    });
    
    if (!response.ok) {
        const error = await response.json();
        throw new Error(error.error || 'Ошибка загрузки файла');
    }
    
    return await response.json();
}

// Запустить задачу
export async function runTask(taskName, params = {}) {
    const response = await fetch('/api/task', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ task: taskName, params })
    });
    
    const data = await response.json();
    if (!response.ok || data.status === 'error') {
        throw new Error(data.message || 'Ошибка выполнения задачи');
    }
    return data.result;
}

// Запрос для визуализации алгоритма Краскала
export async function fetchKruskalVisualization() {
    const response = await fetch('/api/visualize/kruskal', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({}),
    });
    if (!response.ok) {
        let msg = `HTTP ${response.status}`;
        try { msg = (await response.json()).message || msg; } catch (_) {}
        throw new Error(msg);
    }
    const data = await response.json();
    if (data.status !== 'success') {
        throw new Error(data.message || 'Ошибка визуализации');
    }
    return data.result;
}
