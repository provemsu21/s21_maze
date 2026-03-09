let caveCanvas, caveCtx, caveData = null;
let autoRunning = false;
let intervalId = null;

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
    caveData = await response.json();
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
            caveData = await response.json();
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
        caveData = await response.json();
        drawCave();
    }
}

function toggleAuto() {
    const btn = document.getElementById('autoBtn');
    
    if (!autoRunning) {
        autoRunning = true;
        btn.textContent = 'Stop Auto';
        intervalId = setInterval(stepCave, document.getElementById('interval').value);
    } else {
        autoRunning = false;
        btn.textContent = 'Start Auto';
        clearInterval(intervalId);
    }
}

function drawCave() {
    caveCtx.fillStyle = 'black';
    caveCtx.fillRect(0, 0, caveCanvas.width, caveCanvas.height);
    
    if (!caveData) return;
    
    const rows = caveData.rows;
    const cols = caveData.cols;
    const cellSize = Math.min(caveCanvas.width / cols, caveCanvas.height / rows);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * cellSize;
            const y = i * cellSize;
            caveCtx.fillStyle = caveData.grid[i][j] ? 'black' : 'white';
            caveCtx.fillRect(x, y, cellSize, cellSize);
        }
    }
}
