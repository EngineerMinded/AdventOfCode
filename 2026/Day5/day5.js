// Wayne Mack
// Advent Of Code : Day 5
// Rhythmic Factory

const fs = require("fs");


function readBracketedItems(filename) {
    const data = fs.readFileSync(filename, "utf8");

    // Match all [contents]
    const matches = data.match(/\[(.*?)\]/g) || [];

    // Remove the brackets
    return matches.map(item => item.slice(1, -1));
}

function evaluateExpession(currentNumber, data) {

    if (data == "bksp") {
            currentNumber = Math.floor(currentNumber / 10);
    }

    if (data == "octal" || data == "oct") {
        currentNumber =  parseInt(currentNumber.toString(8), 10);
    }

    if (data.includes("->")) {
         const [from, to] = data.split("->");
        currentNumber = Number(String(currentNumber).replaceAll(from, to));
    }   

    else if (data.includes("*")) {
        const multiplier = parseInt(data.replace(/\*/g, ""), 10);
        currentNumber *= multiplier;
    }

    else if (data.includes("/")) {
        const divisor = parseInt(data.replace(/\//g, ""), 10);
            currentNumber = Math.floor(currentNumber / divisor);
    }

    else if (/^\d+$/.test(data)) {
        currentNumber = Number(String(currentNumber) + data);
    }
    return currentNumber;
}

function dataParser(arrayOfData, numberLimit = 3, part2 = false) {
    let currentNumber = 0;
    let numbersreached = 0;
    if (part2) {
        numberLimit = arrayOfData.length + 1;
    }

    for (data of arrayOfData) {

       currentNumber = evaluateExpession(currentNumber,data);
       
        numbersreached++;
        if (numbersreached >= numberLimit) {
            break;
        }
        
    }
    return currentNumber;
}

function generateCombinations(arr, maxLength = arr.length, uniqueOnly = false) {
    const result = [];

    function build(current, available, targetLength) {
        if (current.length === targetLength) {
            result.push([...current]);
            return;
        }

        const source = uniqueOnly ? available : arr;

        for (let i = 0; i < source.length; i++) {
            current.push(source[i]);

            if (uniqueOnly) {
                const nextAvailable = [...available];
                nextAvailable.splice(i, 1);
                build(current, nextAvailable, targetLength);
            } else {
                build(current, available, targetLength);
            }

            current.pop();
        }
    }

    for (let len = 1; len <= Math.min(maxLength, arr.length || maxLength); len++) {
        build([], [...arr], len);
    }

    return result;
}

function getAnswer(data, part2 = false) {
    let allAvailableNumbers = [];
    //get every combination of 3 items from the data array
    let numberlimit = part2? data.length  : 3;
    console.log(`Number Limit: ${numberlimit}`);
    const combinations = generateCombinations(data,numberlimit);
    let answer = 0;
    console.log(`calculating ${combinations.length} combinations`);
    for (let u = 1; u <= numberlimit; u++) {
        for (const combination of combinations) {
           // console.log(`Combination: ${combination}`);
            let nextNumber = dataParser(combination, u, part2);
            if (!allAvailableNumbers.includes(nextNumber)) {
                allAvailableNumbers.push(nextNumber);
            }
        }
    }
    for (const number of allAvailableNumbers) {
        answer += number;
    }
    return answer;
}

function getEveryNumberinCombination(array) {

    let allNumbers = [];

    function getNumbersAtInterval(currentNumber, address){
        for (let g = 0; g < array.length; g++) {
            //console.log(`Current Number: ${currentNumber}, Address: ${address}, Data: ${array[g]}`); 
            let newNumber = evaluateExpession(currentNumber,array[g]);
            if (!(allNumbers.includes(newNumber) || newNumber > 9999)) {
                allNumbers.push(newNumber);
                getNumbersAtInterval(newNumber, g);;
            }
        }
    }

    getNumbersAtInterval(0, 0);

    let answer = 0;
    for (number of allNumbers) {
        answer += number;
    }
    return answer;
}
// Example
const arr = readBracketedItems("example.txt");
console.log(arr);
console.log(getAnswer(arr));
const arr2 = readBracketedItems("puzzle.txt");
console.log(arr2);
console.log(getAnswer(arr2));
console.log(arr);
console.log(getEveryNumberinCombination(arr));
console.log(arr2);
console.log(getEveryNumberinCombination(arr2));
