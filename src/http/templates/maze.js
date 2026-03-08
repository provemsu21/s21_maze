const caveCanvas = document.getElementById('mazeCanvas');
const caveCtx = caveCanvas.getContext('2d');
let mazeData = null;
let solutionPath = [];

const CELL_WIDTH = 50;
const CELL_HEIGHT = 50;
const WALL_THICKNESS = 2;

function openMaze() {
    window.location.href = '/maze.html';
}

function openCave() {
    window.location.href = '/cave.html';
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
        if (!file) {
            input.value = '';
            return;
        }
        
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
    caveCtx.fillStyle = 'white';
    caveCtx.fillRect(0, 0, caveCanvas.width, caveCanvas.height);
    
    if (!mazeData) return;
    
    const rows = mazeData.rows;
    const cols = mazeData.cols;
    const rightWalls = mazeData.rightWalls;
    const bottomWalls = mazeData.bottomWalls;
    
    caveCtx.strokeStyle = 'black';
    caveCtx.lineWidth = WALL_THICKNESS;
    caveCtx.lineCap = 'square';
    
    caveCtx.strokeRect(0, 0, cols * CELL_WIDTH, rows * CELL_HEIGHT);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * CELL_WIDTH;
            const y = i * CELL_HEIGHT;
            
            if (rightWalls[i][j]) {
                caveCtx.beginPath();
                caveCtx.moveTo(x + CELL_WIDTH, y);
                caveCtx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                caveCtx.stroke();
            }
            
            if (bottomWalls[i][j]) {
                caveCtx.beginPath();
                caveCtx.moveTo(x, y + CELL_HEIGHT);
                caveCtx.lineTo(x + CELL_WIDTH, y + CELL_HEIGHT);
                caveCtx.stroke();
            }
        }
    }
    
    drawSolution();
}

function drawSolution() {
    if (solutionPath.length < 2) return;
    
    caveCtx.strokeStyle = 'red';
    caveCtx.lineWidth = 4;
    caveCtx.lineCap = 'round';
    
    caveCtx.beginPath();
    for (let i = 0; i < solutionPath.length; i++) {
        const point = solutionPath[i];
        const x = point.col * CELL_WIDTH + CELL_WIDTH / 2;
        const y = point.row * CELL_HEIGHT + CELL_HEIGHT / 2;
        
        if (i === 0) caveCtx.moveTo(x, y);
        else caveCtx.lineTo(x, y);
    }
    caveCtx.stroke();
}

function updateSpinBoxes() {
    if (mazeData) {
        document.getElementById('startRow').max = mazeData.rows - 1;
        document.getElementById('endRow').max = mazeData.rows - 1;
        document.getElementById('startCol').max = mazeData.cols - 1;
        document.getElementById('endCol').max = mazeData.cols - 1;
    }
}
