export const COLORS = {
    NODE_DEFAULT: '#b6ff00',
    NODE_SELECTED: '#ff00a6',
    EDGE_DEFAULT: '#222222',
    EDGE_SELECTED: '#d6008c',
    EDGE_REJECTED: '#e0e0e0',
    EDGE_CURRENT:  '#ff9500',
};

export const TEST_GRAPH_CONTENT = 
    "0 0 7\n" +
    "A: B D\n" +
    "B: A C E\n" +
    "C: B F G\n" +
    "D: A E\n" +
    "E: B D G\n" +
    "F: C G\n" +
    "G: C E F\n";

export const TASKS_CONFIG = {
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
        title: "Минимальное остовное дерево (Краскал)", 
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
