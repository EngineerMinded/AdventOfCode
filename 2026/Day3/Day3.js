// Wayne Mack
// Advent of Code 2023: Day 3: Foggy Forest
// Runs with Node.js

const fs = require('fs');

// Read file contents
const data = fs.readFileSync('puzzle.txt', 'utf8');

// Split into lines and convert each line into an array of characters
const charArray2D = data
    .trim()
    .split('\n')
    .map(line => line.split(''));

function countSquares(grid, allowRotated = false) {
    const points = [];
    const pointSet = new Set();

    for (let r = 0; r < grid.length; r++) {
        for (let c = 0; c < grid[r].length; c++) {
            if (grid[r][c] === '#') {
                points.push([r, c]);
                pointSet.add(`${r},${c}`);
            }
        }
    }

    let count = 0;

    for (let i = 0; i < points.length; i++) {
        const [x1, y1] = points[i];

        for (let j = i + 1; j < points.length; j++) {
            const [x2, y2] = points[j];

            const dx = x2 - x1;
            const dy = y2 - y1;

            if (!allowRotated && dx !== 0 && dy !== 0)
                continue;

            // First possible square
            const p3 = `${x1 - dy},${y1 + dx}`;
            const p4 = `${x2 - dy},${y2 + dx}`;

            if (pointSet.has(p3) && pointSet.has(p4))
                count++;

            // Second possible square
            const p5 = `${x1 + dy},${y1 - dx}`;
            const p6 = `${x2 + dy},${y2 - dx}`;

            if (pointSet.has(p5) && pointSet.has(p6))
                count++;
        }
    }

    // Every square is found 4 times
    return count / 4;
}

console.log("Number of squares found:", countSquares(charArray2D, false));
console.log("Number of squares found (including rotated):", countSquares(charArray2D, true));
