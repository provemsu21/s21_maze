let mazeCanvas, mazeCtx, mazeData = null;
let solutionPath = [];
let renderParams = {};

document.addEventListener('DOMContentLoaded', function() {
    mazeCanvas = document.getElementById('mazeCanvas');
    mazeCtx = mazeCanvas.getContext('2d');
    
    window.openMaze = openMaze;
    window.openCave = openCave;
    window.closeApp = closeApp;
    window.generateMaze = generateMaze;
    window.loadMaze = loadMaze;
    window.saveMaze = saveMaze;
    window.solveMaze = solveMaze;
});

function openMaze() {
    window.open('/maze.html');
}

function openCave() {
    window.open('/cave.html');
}

function closeApp() { window.close(); }

async function generateMaze() {
    solutionPath = [];

    const rows = document.getElementById('genRows').value;
    const cols = document.getElementById('genCols').value;
    
    const response = await fetch(`/api/maze/generate?rows=${rows}&cols=${cols}`);
    const data = await response.json();
    
    mazeData = {
        rows: data.rows,
        cols: data.cols,
        rightWalls: data.rightWalls,
        bottomWalls: data.bottomWalls
    };
    
    renderParams = data.renderParams;
    
    mazeCanvas.width = renderParams.windowWidth;
    mazeCanvas.height = renderParams.windowHeight;
    
    drawMaze();
}

async function loadMaze() {
    solutionPath = [];

    const input = document.getElementById('loadInput');
    
    input.onchange = async (e) => {
        const file = e.target.files[0];
        if (!file) return;
        
        const fileName = file.name;
        
        const response = await fetch(`/api/maze/load?file=${fileName}`);
        
        if (response.ok) {
            const data = await response.json();

            mazeData = {
                rows: data.rows,
                cols: data.cols,
                rightWalls: data.rightWalls,
                bottomWalls: data.bottomWalls
            };

            renderParams = data.renderParams;

            mazeCanvas.width = renderParams.windowWidth;
            mazeCanvas.height = renderParams.windowHeight;

            updateSpinBoxes();
            drawMaze();
        } else {
            alert('Error: ' + await response.text());
        }
        
        input.value = '';
    };
    
    input.click();
}

async function saveMaze() {
    const filePath = prompt('Path to save Maze:');
    if (filePath) {
        await fetch(`/api/maze/save?file=${filePath}`, { method: 'POST' });
        alert('Saved!');
    }
}

async function solveMaze() {
    const startRow = parseInt(document.getElementById('startRow').value);
    const startCol = parseInt(document.getElementById('startCol').value);
    const endRow = parseInt(document.getElementById('endRow').value);
    const endCol = parseInt(document.getElementById('endCol').value);
    
    const response = await fetch(`/api/maze/solve?startRow=${startRow}&startCol=${startCol}&endRow=${endRow}&endCol=${endCol}`);
    const data = await response.json();
    solutionPath = data.path;
    drawMaze();
}

function drawMaze() {
    mazeCtx.fillStyle = 'white';
    mazeCtx.fillRect(0, 0, mazeCanvas.width, mazeCanvas.height);
    
    if (!mazeData || !renderParams.cellWidth) return;
    
    const rows = mazeData.rows;
    const cols = mazeData.cols;
    
    mazeCtx.strokeStyle = 'black';
    mazeCtx.lineWidth = renderParams.wallThickness;
    mazeCtx.lineCap = 'square';
    
    mazeCtx.strokeRect(0, 0, cols * renderParams.cellWidth, rows * renderParams.cellHeight);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * renderParams.cellWidth;
            const y = i * renderParams.cellHeight;
            
            if (mazeData.rightWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x + renderParams.cellWidth, y);
                mazeCtx.lineTo(x + renderParams.cellWidth, y + renderParams.cellHeight);
                mazeCtx.stroke();
            }

            if (mazeData.bottomWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x, y + renderParams.cellHeight);
                mazeCtx.lineTo(x + renderParams.cellWidth, y + renderParams.cellHeight);
                mazeCtx.stroke();
            }
        }
    }
    
    drawSolution();
}

function drawSolution() {
    if (solutionPath.length < 2 || !renderParams.cellWidth) return;
    
    mazeCtx.strokeStyle = 'red';
    mazeCtx.lineWidth = renderParams.solutionLineWidth;;
    mazeCtx.lineCap = 'round';
    
    mazeCtx.beginPath();
    for (let i = 0; i < solutionPath.length; i++) {
        const point = solutionPath[i];
        const x = point.col * renderParams.cellWidth  + renderParams.cellWidth / 2;
        const y = point.row * renderParams.cellHeight + renderParams.cellHeight / 2;
        
        if (i === 0) mazeCtx.moveTo(x, y);
        else mazeCtx.lineTo(x, y);
    }
    mazeCtx.stroke();
}

function updateSpinBoxes() {
    if (mazeData) {
        document.getElementById('startRow').max = mazeData.rows - 1;
        document.getElementById('endRow').max = mazeData.rows - 1;
        document.getElementById('startCol').max = mazeData.cols - 1;
        document.getElementById('endCol').max = mazeData.cols - 1;
    }
}
