import '@falkordb/canvas';
import { COLORS } from '../utils/constants.js';

let canvas = null;
let firstLoad = true;

// позже добавить переменные конкретно для элементов графа в variables.css
const nodeColor = getComputedStyle(document.documentElement)
    .getPropertyValue('--color-accent').trim() || COLORS.NODE_DEFAULT;

const linkColor = getComputedStyle(document.documentElement)
    .getPropertyValue('--color-text-light').trim() || COLORS.EDGE_DEFAULT;

export function initCanvas() {
    canvas = document.getElementById('graphCanvas');
    if (!canvas) {
        console.error('Элемент <falkordb-canvas> не найден');
        return null;
    }

    canvas.setConfig({
        backgroundColor: getComputedStyle(document.documentElement)
            .getPropertyValue('--color-canvas-bg').trim() || '#fafafa',
        foregroundColor: getComputedStyle(document.documentElement)
            .getPropertyValue('--color-text').trim() || '#222',

        layoutMode: 'force',
        animation: true,
        pinOnDragEnd: false,

        simulation: {
            centerStrength: 0.03,
            chargeStrength: -400,
            velocityDecay: 0.4,
            alphaMin: 0.05,
            warmupTicks: 200,
            workerLayout: true,
        },

        interaction: {
            zoomToFitPadding: 0.1,
        },

        eventHandlers: {
            onNodeClick: (node) => console.log('Клик по узлу:', node),
            onEngineStop: () => {
                if (firstLoad) {
                    canvas.zoomToFit();
                    firstLoad = false;
                }
            },
        },
    });

    return canvas;
}

// позже на фронте будем передавать правильный формат данных
function adaptData(data) {
    const nodes = (data.nodes || []).map((n) => ({
        id: n.id,
        labels: [String(n.label ?? n.id)],
        color: nodeColor,
        visible: true,
        size: 12,
        shape: 'circle',
        caption: 'label',
        data: { label: String(n.label ?? n.id) },
    }));

    const links = (data.edges || []).map((e) => ({
        id: `${e.source}-${e.target}`,
        relationship: '',
        color: linkColor,
        source: e.source,
        target: e.target,
        visible: true,
        width: 2,
        data: {},
    }));

    return { nodes, links };
}

export function setGraphData(data) {
    if (!canvas) return;
    firstLoad = true;
    canvas.setData(adaptData(data));
}

export function getCanvas() {
    return canvas;
}
