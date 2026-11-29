// Проводит тестовый запрос и получаем граф
export async function fetchGraph() {
    try {
        const response = await fetch('/api/graph');
        
        if (!response.ok) {
            throw new Error(`Ошибка HTTP: ${response.status}`);
        }
        
        return await response.json();
    } catch (error) {
        console.error('Ошибка при загрузке графа:', error);
        throw error;
    }
}
