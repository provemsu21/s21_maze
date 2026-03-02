const canvas = document.getElementById('mazeCanvas');
const ctx = canvas.getContext('2d');
let mazeData = null;
let solutionPath = [];

const CELL_WIDTH = 50;
const CELL_HEIGHT = 50;
const WALL_THICKNESS = 2;

function openMaze() {
    window.location.href = '/maze.html';
}

function openCave() { alert('Cave in development'); }
function closeApp() { window.close(); }

async function generateMaze() {
    const rows = document.getElementById('genRows').value;
    const cols = document.getElementById('genCols').value;
    
    const response = await fetch(`/api/maze/generate?rows=${rows}&cols=${cols}`);
    mazeData = await response.json();
    drawMaze();
}

async function loadMaze() {
    const filePath = prompt('Path to load Maze:');
    if (filePath) {
        const response = await fetch(`/api/maze/load?file=${filePath}`);
        mazeData = await response.json();
        updateSpinBoxes();
        drawMaze();
    }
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
    ctx.fillStyle = 'white';
    ctx.fillRect(0, 0, canvas.width, canvas.height);
    
    if (!mazeData) return;
    
    const rows = mazeData.rows;
    const cols = mazeData.cols;
    const rightWalls = mazeData.rightWalls;
    const bottomWalls = mazeData.bottomWalls;
    
    ctx.strokeStyle = 'black';
    ctx.lineWidth = WALL_THICKNESS;
    ctx.lineCap = 'square';
    
    ctx.strokeRect(0, 0, cols * CELL_WIDTH, rows * CELL_HEIGHT);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * CELL_WIDTH;
            const y = i * CELL_HEIGHT;
            
            if (rightWalls[i][j]) {
                ctx.beginPath();
                ctx.moveTo(x + CELL_WIDTH, y);
                ctx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                ctx.stroke();
            }
            
            if (bottomWalls[i][j]) {
                ctx.beginPath();
                ctx.moveTo(x, y + CELL_HEIGHT);
                ctx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                ctx.stroke();
            }
        }
    }
    
    drawSolution();
}

function drawSolution() {
    if (solutionPath.length < 2) return;
    
    ctx.strokeStyle = 'red';
    ctx.lineWidth = 4;
    ctx.lineCap = 'round';
    
    ctx.beginPath();
    for (let i = 0; i < solutionPath.length; i++) {
        const point = solutionPath[i];
        const x = point.col * CELL_WIDTH + CELL_WIDTH / 2;
        const y = point.row * CELL_HEIGHT + CELL_HEIGHT / 2;
        
        if (i === 0) ctx.moveTo(x, y);
        else ctx.lineTo(x, y);
    }
    ctx.stroke();
}

function updateSpinBoxes() {
    if (mazeData) {
        document.getElementById('startRow').max = mazeData.rows - 1;
        document.getElementById('endRow').max = mazeData.rows - 1;
        document.getElementById('startCol').max = mazeData.cols - 1;
        document.getElementById('endCol').max = mazeData.cols - 1;
    }
}
