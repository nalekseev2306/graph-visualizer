import '@falkordb/canvas';
import { COLORS } from '../utils/constants.js';


let canvas = null;
let currentData = { nodes: [], links: [] };
let firstLoad = true;
let isDirected = false;

const edgeMap = new Map();

const nodeColor = getComputedStyle(document.documentElement)
    .getPropertyValue('--color-accent').trim() || COLORS.NODE_DEFAULT;
const linkColor = getComputedStyle(document.documentElement)
    .getPropertyValue('--color-text').trim() || COLORS.EDGE_DEFAULT;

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
            zoomToFitDelay: 300,
        },

        captionsKeys: ['label', 'weight'],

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

function adaptData(newData) {
    edgeMap.clear();

    const rawNodes = newData.nodes || [];
    const rawEdges = newData.edges || [];

    const labelById = new Map();
    rawNodes.forEach(n => {
        labelById.set(String(n.id), String(n.label ?? n.id));
    });

    const resolveLabel = (v) => {
        if (v == null) return '';
        if (typeof v === 'object') return String(v.label ?? v.id ?? '');
        const key = String(v);
        if (labelById.has(key)) return labelById.get(key);
        return key.trim();
    };

    const nodes = rawNodes.map(n => ({
        id: String(n.label ?? n.id),
        labels: [String(n.label ?? n.id)],
        color: nodeColor,
        visible: true,
        size: 12,
        shape: 'circle',
        caption: 'label',
        data: { label: String(n.label ?? n.id) },
    }));

    const links = rawEdges.map((e, index) => {
        const edgeId = `edge-${index}`;
        const sLabel = resolveLabel(e.source);
        const tLabel = resolveLabel(e.target);

        edgeMap.set(`${sLabel}|${tLabel}`, edgeId);
        edgeMap.set(`${tLabel}|${sLabel}`, edgeId);

        const weightText = (e.weight !== undefined && e.weight !== null) ? String(e.weight) : '';
        return {
            id: edgeId,
            relationship: weightText,
            color: linkColor,
            source: sLabel,
            target: tLabel,
            visible: true,
            width: 2,
            arrowSize: isDirected ? 10 : 0,
            fontSize: 12,
            data: { weight: e.weight },
        };
    });

    return { nodes, links };
}

export function setGraphData(data) {
    if (!canvas || !data) return;
    isDirected = data.directed || false;
    const adapted = adaptData(data);
    currentData = adapted;
    canvas.setData(adapted);
}

export function getCanvas() {
    return canvas;
}

export function highlight(nodeIds = [], edgeIds = []) {
    if (!canvas) return;

    const graphData = canvas.getGraphData();
    if (!graphData) return;

    graphData.nodes.forEach(n => { n.color = COLORS.NODE_DEFAULT; });
    graphData.links.forEach(l => { l.color = COLORS.EDGE_DEFAULT; });

    const nodeIdSet = new Set(nodeIds.map(String));
    graphData.nodes.forEach(n => {
        if (nodeIdSet.has(String(n.id))) {
            n.color = COLORS.NODE_SELECTED;
        }
    });

    const edgeIdSet = new Set(edgeIds.map(String));
    graphData.links.forEach(l => {
        if (edgeIdSet.has(String(l.id))) {
            l.color = COLORS.EDGE_SELECTED;
        }
    });

    canvas.refresh();
}

export function highlightMST(mstEdges = []) {
    if (!Array.isArray(mstEdges) || mstEdges.length === 0) {
        highlight();
        return;
    }

    const edgeIds = [];
    const nodeIds = new Set();
    const notFound = [];

    mstEdges.forEach(edge => {
        const from = String(edge.from);
        const to = String(edge.to);

        nodeIds.add(edge.from);
        nodeIds.add(edge.to);

        const edgeId = edgeMap.get(`${from}|${to}`);
        if (edgeId) {
            edgeIds.push(edgeId);
        } else {
            notFound.push(`${from} - ${to}`);
        }
    });

    highlight(Array.from(nodeIds), edgeIds);
}
