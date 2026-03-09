let mazeCanvas, mazeCtx, mazeData = null;
let mazeSolutionPath = [];
let mazeRenderParams = {};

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
    mazeSolutionPath = [];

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
    
    mazeRenderParams = data.renderParams;
    
    mazeCanvas.width = mazeRenderParams.windowWidth;
    mazeCanvas.height = mazeRenderParams.windowHeight;
    
    drawMaze();
}

async function loadMaze() {
    mazeSolutionPath = [];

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

            mazeRenderParams = data.renderParams;

            mazeCanvas.width = mazeRenderParams.windowWidth;
            mazeCanvas.height = mazeRenderParams.windowHeight;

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
    mazeSolutionPath = data.path;

    drawMaze();
}

function drawMaze() {
    mazeCtx.fillStyle = 'white';
    mazeCtx.fillRect(0, 0, mazeCanvas.width, mazeCanvas.height);
    
    if (!mazeData || !mazeRenderParams.cellWidth) return;
    
    const rows = mazeData.rows;
    const cols = mazeData.cols;
    
    mazeCtx.strokeStyle = 'black';
    mazeCtx.lineWidth = mazeRenderParams.wallThickness;
    mazeCtx.lineCap = 'square';
    
    mazeCtx.strokeRect(0, 0, cols * mazeRenderParams.cellWidth, rows * mazeRenderParams.cellHeight);
    
    for (let i = 0; i < rows; i++) {
        for (let j = 0; j < cols; j++) {
            const x = j * mazeRenderParams.cellWidth;
            const y = i * mazeRenderParams.cellHeight;
            
            if (mazeData.rightWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x + mazeRenderParams.cellWidth, y);
                mazeCtx.lineTo(x + mazeRenderParams.cellWidth, y + mazeRenderParams.cellHeight);
                mazeCtx.stroke();
            }

            if (mazeData.bottomWalls[i][j]) {
                mazeCtx.beginPath();
                mazeCtx.moveTo(x, y + mazeRenderParams.cellHeight);
                mazeCtx.lineTo(x + mazeRenderParams.cellWidth, y + mazeRenderParams.cellHeight);
                mazeCtx.stroke();
            }
        }
    }
    
    drawSolution();
}

function drawSolution() {
    if (mazeSolutionPath.length < 2 || !mazeRenderParams.cellWidth) return;
    
    mazeCtx.strokeStyle = 'red';
    mazeCtx.lineWidth = mazeRenderParams.solutionLineWidth;;
    mazeCtx.lineCap = 'round';
    
    mazeCtx.beginPath();
    for (let i = 0; i < mazeSolutionPath.length; i++) {
        const point = mazeSolutionPath[i];
        const x = point.col * mazeRenderParams.cellWidth  + mazeRenderParams.cellWidth / 2;
        const y = point.row * mazeRenderParams.cellHeight + mazeRenderParams.cellHeight / 2;
        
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
