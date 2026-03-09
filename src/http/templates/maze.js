let mazeCanvas, mazeCtx, mazeData = null;
let solutionPath = [];

const CELL_WIDTH = 50;
const CELL_HEIGHT = 50;
const WALL_THICKNESS = 2;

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
    mazeData = await response.json();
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
            mazeData = await response.json();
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
    
    if (!mazeData) return;
    
    const rows = mazeData.rows;
    const cols = mazeData.cols;
    const rightWalls = mazeData.rightWalls;
    const bottomWalls = mazeData.bottomWalls;
    
    mazeCtx.strokeStyle = 'black';
    mazeCtx.lineWidth = WALL_THICKNESS;
    mazeCtx.lineCap = 'square';
    
    mazeCtx.strokeRect(0, 0, cols * CELL_WIDTH, rows * CELL_HEIGHT);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * CELL_WIDTH;
            const y = i * CELL_HEIGHT;
            
            if (rightWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x + CELL_WIDTH, y);
                mazeCtx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                mazeCtx.stroke();
            }
            
            if (bottomWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x, y + CELL_HEIGHT);
                mazeCtx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                mazeCtx.stroke();
            }
        }
    }
    
    drawSolution();
}

function drawSolution() {
    if (solutionPath.length < 2) return;
    
    mazeCtx.strokeStyle = 'red';
    mazeCtx.lineWidth = 4;
    mazeCtx.lineCap = 'round';
    
    mazeCtx.beginPath();
    for (let i = 0; i < solutionPath.length; i++) {
        const point = solutionPath[i];
        const x = point.col * CELL_WIDTH + CELL_WIDTH / 2;
        const y = point.row * CELL_HEIGHT + CELL_HEIGHT / 2;
        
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
