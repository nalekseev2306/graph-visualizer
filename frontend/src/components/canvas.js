import '@falkordb/canvas';
import { COLORS } from '../utils/constants.js';


let canvas = null;
let firstLoad = true;
let isDirected = false;

const edgeMap = new Map();

function registerEdge(fromLabel, toLabel, edgeId) {
    let byTarget = edgeMap.get(fromLabel);
    if (!byTarget) edgeMap.set(fromLabel, byTarget = new Map());
    byTarget.set(toLabel, edgeId);

    byTarget = edgeMap.get(toLabel);
    if (!byTarget) edgeMap.set(toLabel, byTarget = new Map());
    byTarget.set(fromLabel, edgeId);
}

function findEdgeId(fromLabel, toLabel) {
    return edgeMap.get(fromLabel)?.get(toLabel) ?? null;
}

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

    const toLabel = (ref) => {
        if (ref == null) return '';
        if (typeof ref === 'object') return String(ref.label ?? ref.id ?? '');
        return labelById.get(String(ref)) ?? String(ref).trim();
    };

    const nodes = rawNodes.map(n => {
        const label = String(n.label ?? n.id);
        return {
            id: label,
            labels: [label],
            color: nodeColor,
            visible: true,
            size: 12,
            shape: 'circle',
            caption: 'label',
            data: { label },
        };
    });

    const links = rawEdges.map((e, index) => {
        const edgeId = `edge-${index}`;
        const from = toLabel(e.source);
        const to = toLabel(e.target);

        registerEdge(from, to, edgeId);

        return {
            id: edgeId,
            relationship: e.weight != null ? String(e.weight) : '',
            color: linkColor,
            source: from,
            target: to,
            visible: true,
            width: 3,
            arrowSize: isDirected ? 10 : 0,
            fontSize: 12,
            data: { weight: e.weight },
        };
    });

    return { nodes, links };
}

export function setGraphData(data) {
    if (!canvas || !data) return;
    isDirected = Boolean(data.directed);
    const adapted = adaptData(data);
    canvas.setData(adapted);
}

export function getCanvas() {
    return canvas;
}

export function highlight(nodeLabels = [], edgeRefs = []) {
    if (!canvas) return;
    const graphData = canvas.getGraphData();
    if (!graphData) return;

    graphData.nodes.forEach(n => { n.color = COLORS.NODE_DEFAULT; });
    graphData.links.forEach(l => { l.color = COLORS.EDGE_DEFAULT; });

    const edgeIds = new Set();
    for (const ref of edgeRefs) {
        let id = null;
        if (typeof ref === 'string') {
            id = ref;
        } else if (ref && typeof ref === 'object') {
            const from = String(ref.from ?? '').trim();
            const to = String(ref.to ?? '').trim();
            id = findEdgeId(from, to);
            if (!id) console.warn(`highlight: ребро не найдено: ${from} - ${to}`);
        }
        if (id) edgeIds.add(String(id));
    }

    const nodeSet = new Set(nodeLabels.map(String));
    graphData.nodes.forEach(n => {
        if (nodeSet.has(String(n.id))) n.color = COLORS.NODE_SELECTED;
    });
    graphData.links.forEach(l => {
        if (edgeIds.has(String(l.id))) l.color = COLORS.EDGE_SELECTED;
    });

    canvas.refresh();
}

export function applyVisualizationStep(step) {
    if (!canvas || !step) return;
    const graphData = canvas.getGraphData();
    if (!graphData) return;

    graphData.nodes.forEach(n => { n.color = COLORS.NODE_DEFAULT; });
    graphData.links.forEach(l => { l.color = COLORS.EDGE_DEFAULT; });

    const mstEdgeIds = new Set();
    const rejectedEdgeIds = new Set();
    let currentEdgeId = null;
    const mstNodeLabels = new Set();

    for (const e of (step.mstEdges || [])) {
        const id = findEdgeId(e.from, e.to);
        if (id) mstEdgeIds.add(String(id));
        mstNodeLabels.add(e.from);
        mstNodeLabels.add(e.to);
    }
    for (const e of (step.rejectedEdges || [])) {
        const id = findEdgeId(e.from, e.to);
        if (id) rejectedEdgeIds.add(String(id));
    }
    if (step.currentEdge) {
        const id = findEdgeId(step.currentEdge.from, step.currentEdge.to);
        if (id) currentEdgeId = String(id);
    }

    graphData.nodes.forEach(n => {
        if (mstNodeLabels.has(String(n.id))) n.color = COLORS.NODE_SELECTED;
    });

    graphData.links.forEach(l => {
        const id = String(l.id);
        if (mstEdgeIds.has(id)) l.color = COLORS.EDGE_SELECTED;
        else if (rejectedEdgeIds.has(id)) l.color = COLORS.EDGE_REJECTED;
        else if (currentEdgeId === id) l.color = COLORS.EDGE_CURRENT;
    });

    canvas.refresh();
}
