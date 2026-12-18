const words = ["apple", "banana", "cherry", "grape", "lemon", "planet", "rocket", "sun", "cloud", "river"];
const startButton = document.getElementById("start-button");
const typingInput = document.getElementById("typing-input");
const wordDisplay = document.getElementById("word-display");
const scoreDisplay = document.getElementById("score");
const timerDisplay = document.getElementById("timer");
const accuracyDisplay = document.getElementById("accuracy");
const wpmDisplay = document.getElementById("wpm");

let score = 0;
let gameStarted = false;
let timeLeft = 120;
let timerInterval;
let totalAttempts = 0;
let correctAttempts = 0;
let correctWords = 0;

function pickRandomWord() {
    const randomIndex = Math.floor(Math.random() * words.length);
    const randomWord = words[randomIndex];
    wordDisplay.textContent = randomWord;
    typingInput.value = "";
}

function updateTimer() {
    if (timeLeft > 0) {
        timeLeft--;
        timerDisplay.textContent = "Time: " + timeLeft + "s";
        updateWpmDisplay();
    } else {
        clearInterval(timerInterval);
        timerInterval = null;
        typingInput.disabled = true;
        updateWpmDisplay();
        console.log("Game over! Final score: " + score);
    }
}

function updateAccuracyDisplay() {
    const accuracyValue = totalAttempts === 0 ? 0 : Math.round((correctAttempts / totalAttempts) * 100);
    accuracyDisplay.textContent = "Accuracy: " + accuracyValue + "%";
    return accuracyValue;
}

function updateWpmDisplay() {
    const elapsedSeconds = 120 - timeLeft;
    const minutes = elapsedSeconds / 60;
    const wpmValue = minutes <= 0 ? 0 : Math.round(correctWords / minutes);
    wpmDisplay.textContent = "WPM: " + wpmValue;
    return wpmValue;
}

function startGame() {
    if (gameStarted) return;

    gameStarted = true;
    typingInput.disabled = false;
    score = 0;
    totalAttempts = 0;
    correctAttempts = 0;
    correctWords = 0;
    scoreDisplay.textContent = "Score: 0";
    timeLeft = 120;
    timerDisplay.textContent = "Time: 120s";
    updateAccuracyDisplay();
    updateWpmDisplay();

    pickRandomWord();
    timerInterval = setInterval(updateTimer, 1000);
}

startButton.addEventListener("click", startGame);

typingInput.addEventListener("input", function () {
    if (!gameStarted || timeLeft <= 0) return;

    const typedValue = typingInput.value.trim();
    const targetWord = wordDisplay.textContent;

    if (typedValue.length >= targetWord.length) {
        totalAttempts += 1;

        if (typedValue === targetWord) {
            correctAttempts += 1;
            correctWords += 1;
            score += 50;
            scoreDisplay.textContent = "Score: " + score;
            pickRandomWord();
        } else {
            score = Math.max(0, score - 5);
            scoreDisplay.textContent = "Score: " + score;
        }

        typingInput.value = "";
        updateAccuracyDisplay();
        updateWpmDisplay();
    }
});

pickRandomWord();
typingInput.disabled = true;
updateAccuracyDisplay();
updateWpmDisplay();

function wrong() {
    score = Math.max(0, score - 10);
    scoreDisplay.textContent = "Score: " + score;
}

function accuracy() {
    return updateAccuracyDisplay();
}

