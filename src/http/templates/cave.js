let caveCanvas, caveCtx, caveData = null;
let caveAutoRunning = false;
let caveIntervalId = null;
let caveRenderParams = {};

document.addEventListener('DOMContentLoaded', () => {
    caveCanvas = document.getElementById('caveCanvas');
    caveCtx = caveCanvas.getContext('2d');
    
    window.generateCave = generateCave;
    window.loadCave = loadCave;
    window.saveCave = saveCave;
    window.stepCave = stepCave;
    window.toggleAuto = toggleAuto;
    
    document.getElementById('autoBtn').onclick = toggleAuto;
});


async function generateCave() {
    const rows = document.getElementById('genRows').value;
    const cols = document.getElementById('genCols').value;
    const alive = document.getElementById('aliveFactor').value;
    const death = document.getElementById('deathFactor').value;
    const spawn = document.getElementById('spawnFactor').value;
    
    const response = await fetch(`/api/cave/generate?rows=${rows}&cols=${cols}&alive=${alive}&death=${death}&spawn=${spawn}`);
    const data = await response.json();
    
    caveData = {
        rows: data.rows,
        cols: data.cols,
        grid: data.grid
    };

    caveRenderParams = data.renderParams;
    
    caveCanvas.width = caveRenderParams.windowWidth;
    caveCanvas.height = caveRenderParams.windowHeight;

    drawCave();
}

async function loadCave() {
    const input = document.getElementById('loadInput');

    input.onchange = async (e) => {
        const file = e.target.files[0];
        if (!file) return;
        
        const fileName = file.name;
        
        const response = await fetch(`/api/cave/load?file=${fileName}`);

        if (response.ok) {
            const data = await response.json();

            caveData = {
                rows: data.rows,
                cols: data.cols,
                grid: data.grid
            };

            caveRenderParams = data.renderParams;

            caveCanvas.width = caveRenderParams.windowWidth;
            caveCanvas.height = caveRenderParams.windowHeight;

            drawCave();
        } else {
            alert('Error: ' + await response.text());
        }

        input.value = '';
    };
    input.click();
}

async function saveCave() {
    const filePath = prompt('Path to save Cave:');

    if (filePath) {
        await fetch(`/api/cave/save?file=${filePath}`, { method: 'POST' });
        alert('Saved!');
    }
}

async function stepCave() {
    const response = await fetch('/api/cave/step', { 
        method: 'POST'
    });

    if (response.ok) {
        const data = await response.json();
        caveData.grid = data.grid;
        
        drawCave();
    }
}

function toggleAuto() {
    const btn = document.getElementById('autoBtn');
    
    if (!caveAutoRunning) {
        caveAutoRunning = true;
        btn.textContent = 'Stop Auto';
        caveIntervalId = setInterval(stepCave, document.getElementById('interval').value);
    } else {
        caveAutoRunning = false;
        btn.textContent = 'Start Auto';
        clearInterval(caveIntervalId);
    }
}

function drawCave() {
    caveCtx.fillStyle = 'black';
    caveCtx.fillRect(0, 0, caveCanvas.width, caveCanvas.height);
    
    if (!caveData || !caveRenderParams.cellWidth) return;
    
    const rows = caveData.rows;
    const cols = caveData.cols;
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * caveRenderParams.cellWidth;
            const y = i * caveRenderParams.cellHeight;

            caveCtx.fillStyle = caveData.grid[i][j] ? 'black' : 'white';

            caveCtx.fillRect(x, y, caveRenderParams.cellWidth, caveRenderParams.cellHeight);
        }
    }
}
