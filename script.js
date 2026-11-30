
// ======================================
// UNO: LOOP & PLAY
// COMPLETE SCRIPT WITH SOUND EFFECTS
// ======================================


// 1. GET HTML ELEMENTS

const playBtn = document.getElementById("playBtn");
const rulesBtn = document.getElementById("rulesBtn");

const homeScreen = document.getElementById("homeScreen");
const setupScreen = document.getElementById("setupScreen");
const gameScreen = document.getElementById("gameScreen");

const playerCount = document.getElementById("playerCount");
const playerFields = document.getElementById("playerFields");

const backBtn = document.getElementById("backBtn");
const startGameBtn = document.getElementById("startGameBtn");

const opponentsArea = document.getElementById("opponentsArea");
const scoreboardArea = document.getElementById("scoreboardArea");

const myPlayerName = document.getElementById("myPlayerName");
const turnText = document.getElementById("turnText");
const myCards = document.getElementById("myCards");

const drawBtn = document.getElementById("drawBtn");
const unoBtn = document.getElementById("unoBtn");
const exitBtn = document.getElementById("exitBtn");


// 2. GAME VARIABLES

let players = [];
let gameState = null;
let isBusy = false;


// ======================================
// 3. SOUND SYSTEM
// ======================================

let soundEnabled = true;
let audioContext = null;

function initializeAudio() {

    if (!audioContext) {

        const AudioContextClass =
            window.AudioContext || window.webkitAudioContext;

        if (AudioContextClass) {
            audioContext = new AudioContextClass();
        }

    }

    if (audioContext && audioContext.state === "suspended") {
        audioContext.resume();
    }

}


function playTone(
    frequency,
    duration = 0.15,
    type = "sine",
    volume = 0.10,
    delay = 0
) {

    if (!soundEnabled) return;

    initializeAudio();

    if (!audioContext) return;

    const oscillator = audioContext.createOscillator();
    const gain = audioContext.createGain();

    const startTime = audioContext.currentTime + delay;

    oscillator.type = type;
    oscillator.frequency.setValueAtTime(frequency, startTime);

    gain.gain.setValueAtTime(0.001, startTime);

    gain.gain.exponentialRampToValueAtTime(
        volume,
        startTime + 0.02
    );

    gain.gain.exponentialRampToValueAtTime(
        0.001,
        startTime + duration
    );

    oscillator.connect(gain);
    gain.connect(audioContext.destination);

    oscillator.start(startTime);
    oscillator.stop(startTime + duration);

}


// Normal card play

function playCardSound() {

    playTone(520, 0.12, "triangle", 0.10);
    playTone(720, 0.10, "sine", 0.07, 0.08);

}


// Card draw

function playDrawSound() {

    playTone(320, 0.13, "triangle", 0.10);
    playTone(250, 0.12, "triangle", 0.08, 0.10);

}


// Special card sounds

function playSpecialSound(value) {

    switch (value) {

        case "Skip":

            playTone(700, 0.13, "square", 0.07);
            playTone(400, 0.18, "square", 0.07, 0.12);

            break;


        case "Reverse":

            playTone(450, 0.15, "sawtooth", 0.07);
            playTone(650, 0.15, "sawtooth", 0.07, 0.12);
            playTone(850, 0.15, "sawtooth", 0.07, 0.24);

            break;


        case "Draw Two":

            playTone(300, 0.18, "square", 0.08);
            playTone(240, 0.18, "square", 0.08, 0.15);

            break;


        case "Wild":

            playTone(500, 0.15, "sine", 0.09);
            playTone(650, 0.15, "sine", 0.09, 0.12);
            playTone(800, 0.20, "sine", 0.09, 0.24);

            break;


        case "Wild Draw Four":

            playTone(400, 0.16, "square", 0.08);
            playTone(550, 0.16, "square", 0.08, 0.14);
            playTone(700, 0.20, "square", 0.08, 0.28);

            break;

    }

}


// UNO announcement

function playUnoSound() {

    playTone(600, 0.18, "sine", 0.10);
    playTone(850, 0.25, "sine", 0.10, 0.18);

}


// Winner celebration

function playWinnerSound() {

    playTone(523, 0.25, "sine", 0.10);
    playTone(659, 0.25, "sine", 0.10, 0.20);
    playTone(784, 0.25, "sine", 0.10, 0.40);
    playTone(1047, 0.50, "sine", 0.12, 0.60);

}


// Button click

function playClickSound() {

    playTone(650, 0.07, "sine", 0.05);

}


// Create Sound ON/OFF button

function createSoundButton() {

    if (document.getElementById("soundToggleBtn")) return;

    const button = document.createElement("button");

    button.id = "soundToggleBtn";
    button.type = "button";
    button.textContent = "🔊 Sound ON";

    button.style.cssText = `
        position: fixed;
        bottom: 22px;
        right: 22px;
        z-index: 99999;
        padding: 12px 20px;
        border: 1px solid rgba(255,255,255,0.2);
        border-radius: 30px;
        background: #211d3d;
        color: white;
        font-size: 14px;
        font-weight: bold;
        cursor: pointer;
        box-shadow: 0 5px 20px rgba(0,0,0,0.3);
    `;

    button.addEventListener("click", function() {

        soundEnabled = !soundEnabled;

        button.textContent = soundEnabled
            ? "🔊 Sound ON"
            : "🔇 Sound OFF";

        if (soundEnabled) {

            initializeAudio();
            playClickSound();

        }

    });

    document.body.appendChild(button);

}


// Create button

createSoundButton();


// Browser audio permission after first interaction

document.addEventListener(
    "pointerdown",
    initializeAudio,
    { once: true }
);


// General button click sounds

document.addEventListener("click", function(event) {

    const button = event.target.closest("button");

    if (!button) return;

    if (button.id === "soundToggleBtn") return;

    if (
        button.classList.contains("playing-card") ||
        button.id === "drawBtn" ||
        button.id === "unoBtn"
    ) return;

    playClickSound();

});


// ======================================
// 4. NOTIFICATION
// ======================================

function showGameMessage(message, type = "error") {

    const oldPopup = document.querySelector(".game-notification");

    if (oldPopup) oldPopup.remove();

    const popup = document.createElement("div");

    popup.className = "game-notification";

    if (type === "success" || type === "warning") {
        popup.classList.add(type);
    }

    const heading =
        type === "success" ? "🎉 AWESOME!" :
        type === "warning" ? "⚠️ WAIT!" :
        "🚫 INVALID MOVE!";

    const title = document.createElement("h3");
    title.textContent = heading;

    const description = document.createElement("p");
    description.textContent = message;

    popup.appendChild(title);
    popup.appendChild(description);

    document.body.appendChild(popup);

    setTimeout(() => {
        if (popup.isConnected) popup.remove();
    }, 2500);

}


// ======================================
// 5. SEND COMMAND TO BACKEND
// ======================================

async function sendCommand(command) {

    const response = await fetch("/api/command", {

        method: "POST",

        headers: {
            "Content-Type": "application/json"
        },

        body: JSON.stringify(command)

    });

    const data = await response.json();

    if (!response.ok || data.status === "error") {

        throw new Error(
            data.message || "Something went wrong."
        );

    }

    return data;

}


// ======================================
// 6. WINNER SCREEN
// ======================================

function showWinnerScreen(winner) {

    if (document.getElementById("winnerScreen")) return;

    playWinnerSound();

    const overlay = document.createElement("div");

    overlay.id = "winnerScreen";
    overlay.className = "winner-overlay";

    const confetti = document.createElement("div");
    confetti.className = "confetti-container";

    for (let i = 0; i < 70; i++) {

        const piece = document.createElement("span");

        piece.className = "confetti-piece";
        piece.style.left = Math.random() * 100 + "%";

        piece.style.animationDelay =
            Math.random() * 3 + "s";

        piece.style.setProperty(
            "--drift",
            (Math.random() * 200 - 100) + "px"
        );

        confetti.appendChild(piece);

    }

    const content = document.createElement("div");
    content.className = "winner-content";

    const trophy = document.createElement("div");
    trophy.className = "winner-trophy";
    trophy.textContent = "🏆";

    const heading = document.createElement("h1");
    heading.textContent = "WE HAVE A WINNER!";

    const winnerName = document.createElement("h2");
    winnerName.textContent = winner + " WINS!";

    const winnerData = gameState.players.find(
        player => player.name === winner
    );

    const finalScore = document.createElement("h2");
    finalScore.className = "winner-final-score";

    finalScore.textContent =
        "🏆 Final Score: " + (winnerData?.score || 0) + " Points";

    const message = document.createElement("p");
    message.textContent =
        "Amazing game! You conquered the UNO battle!";

    const playAgainBtn = document.createElement("button");
    playAgainBtn.className = "winner-play-again";
    playAgainBtn.textContent = "🎮 PLAY AGAIN";

    const homeBtn = document.createElement("button");
    homeBtn.className = "winner-home-btn";
    homeBtn.textContent = "🏠 BACK TO HOME";

    content.append(
        trophy,
        heading,
        winnerName,
        finalScore,
        message,
        playAgainBtn,
        homeBtn
    );

    overlay.append(confetti, content);

    document.body.appendChild(overlay);


    // PLAY AGAIN

    playAgainBtn.addEventListener("click", async function() {

        if (isBusy) return;

        try {

            isBusy = true;
            playAgainBtn.disabled = true;

            const data = await sendCommand({
                action: "start",
                players: players
            });

            gameState = data.state;

            overlay.remove();

            renderGame();

            showGameMessage(
                "A new UNO battle has started!",
                "success"
            );

        }

        catch (error) {

            showGameMessage(error.message);

        }

        finally {

            isBusy = false;
            playAgainBtn.disabled = false;

            renderGame();

            startComputerIfNeeded();

        }

    });


    // BACK TO HOME

    homeBtn.addEventListener("click", function() {

        overlay.remove();

        gameScreen.classList.add("hidden");
        homeScreen.classList.remove("hidden");

        gameState = null;

    });

}


// ======================================
// 7. HOME AND SETUP
// ======================================

playBtn.addEventListener("click", function() {

    homeScreen.classList.add("hidden");
    setupScreen.classList.remove("hidden");

});


function createPlayerFields() {

    const count = Number(playerCount.value);

    playerFields.innerHTML = "";

    for (let i = 1; i <= count; i++) {

        const playerBox = document.createElement("div");

        playerBox.className = "player-box";

        playerBox.innerHTML = `

            <h3>🎮 Player ${i}</h3>

            <label>Player Name</label>

            <input
                type="text"
                class="player-name"
                placeholder="Enter player ${i} name"
                required
            >

            <label>Player Type</label>

            <select class="player-type">

                <option value="human">Human</option>

                <option value="computer">Computer</option>

            </select>

        `;

        playerFields.appendChild(playerBox);

    }

}

playerCount.addEventListener("change", createPlayerFields);


backBtn.addEventListener("click", function() {

    setupScreen.classList.add("hidden");
    homeScreen.classList.remove("hidden");

});


// ======================================
// 8. START GAME
// ======================================

startGameBtn.addEventListener("click", async function() {

    if (isBusy) return;

    const names = document.querySelectorAll(".player-name");
    const types = document.querySelectorAll(".player-type");

    players = [];

    for (let i = 0; i < names.length; i++) {

        const name = names[i].value.trim();

        if (!name) {

            showGameMessage(
                "Please enter Player " + (i + 1) + "'s name.",
                "warning"
            );

            names[i].focus();

            return;

        }

        players.push({

            name: name,

            computer: types[i].value === "computer"

        });

    }

    try {

        isBusy = true;
        startGameBtn.disabled = true;

        const data = await sendCommand({

            action: "start",
            players: players

        });

        gameState = data.state;

        setupScreen.classList.add("hidden");
        gameScreen.classList.remove("hidden");

        renderGame();

        showGameMessage(
            "Your UNO game has started!",
            "success"
        );

    }

    catch (error) {

        showGameMessage(
            "Could not start game: " + error.message
        );

    }

    finally {

        isBusy = false;
        startGameBtn.disabled = false;

        renderGame();

        startComputerIfNeeded();

    }

});


// ======================================
// 9. COMPUTER PLAYER
// ======================================

function wait(ms) {

    return new Promise(resolve => setTimeout(resolve, ms));

}


function chooseComputerColor(hand) {

    const colors = ["Red", "Blue", "Green", "Yellow"];

    const counts = {
        Red: 0,
        Blue: 0,
        Green: 0,
        Yellow: 0
    };

    hand.forEach(card => {

        if (counts[card.color] !== undefined) {
            counts[card.color]++;
        }

    });

    return colors.reduce((best, color) => {

        return counts[color] > counts[best] ? color : best;

    }, "Red");

}


function startComputerIfNeeded() {

    if (
        !isBusy &&
        gameState &&
        !gameState.gameOver &&
        gameState.players[gameState.currentPlayerIndex] &&
        gameState.players[gameState.currentPlayerIndex].computer
    ) {

        runComputerTurns();

    }

}


async function runComputerTurns() {

    if (isBusy || !gameState || gameState.gameOver) {
        return;
    }

    isBusy = true;

    try {

        let safetyCounter = 0;

        while (
            gameState &&
            !gameState.gameOver &&
            safetyCounter < 100
        ) {

            const computer =
                gameState.players[gameState.currentPlayerIndex];

            if (!computer || !computer.computer) {
                break;
            }

            safetyCounter++;

            turnText.textContent =
                "🤖 " + computer.name + " is thinking...";

            await wait(1000);

            const hand = computer.hand;

            const topCard = gameState.topCard;

            const activeColor = gameState.activeColor;

            let playablePosition = -1;

            for (let i = 0; i < hand.length; i++) {

                const card = hand[i];

                if (
                    card.color === "Wild" ||
                    card.color === activeColor ||
                    card.value === topCard.value
                ) {

                    playablePosition = i + 1;

                    break;

                }

            }

            if (playablePosition !== -1) {

                const selectedCard =
                    hand[playablePosition - 1];

                let chosenColor = "";

                if (selectedCard.color === "Wild") {

                    chosenColor =
                        chooseComputerColor(hand);

                }

                const data = await sendCommand({

                    action: "play",

                    position: playablePosition,

                    color: chosenColor

                });

                gameState = data.state;

                // COMPUTER CARD SOUND

                playCardSound();

                if (
                    selectedCard.value === "Skip" ||
                    selectedCard.value === "Reverse" ||
                    selectedCard.value === "Draw Two" ||
                    selectedCard.value === "Wild" ||
                    selectedCard.value === "Wild Draw Four"
                ) {

                    playSpecialSound(selectedCard.value);

                }

                renderGame();

                if (!gameState.gameOver) {

                    showGameMessage(
                        "🤖 " + computer.name +
                        " played " + selectedCard.value + "!",
                        "success"
                    );

                }

            }

            else {

                const data = await sendCommand({

                    action: "draw"

                });

                gameState = data.state;

                // COMPUTER DRAW SOUND

                playDrawSound();

                renderGame();

                showGameMessage(
                    "🤖 " + computer.name + " drew a card!",
                    "warning"
                );

            }

            await wait(900);

        }

    }

    catch (error) {

        showGameMessage(
            "Computer turn error: " + error.message
        );

    }

    finally {

        isBusy = false;

        renderGame();

        startComputerIfNeeded();

    }

}


// ======================================
// 10. CARD SYMBOLS
// ======================================

function getCardSymbol(value) {

    const symbols = {

        "Skip": "🚫",

        "Reverse": "🔄",

        "Draw Two": "+2",

        "Wild": "🌈",

        "Wild Draw Four": "+4"

    };

    return symbols[value] || value;

}


// ======================================
// 11. SCOREBOARD DISPLAY
// ======================================

function renderScoreboard() {

    if (!scoreboardArea || !gameState) return;

    scoreboardArea.innerHTML = "";

    let scores = gameState.scoreboard || [];

    if (!scores.length) {

        scores = gameState.players.map(player => ({

            name: player.name,

            score: player.score || 0

        }));

        scores.sort((a, b) => b.score - a.score);

    }

    scores.forEach((player, index) => {

        const card = document.createElement("div");

        card.className = "scoreboard-player";

        const rank = document.createElement("span");

        rank.className = "scoreboard-rank";

        rank.textContent =
            "🏆 Rank " + (player.rank || index + 1);

        const name = document.createElement("span");

        name.className = "scoreboard-name";

        name.textContent = player.name;

        const score = document.createElement("span");

        score.className = "scoreboard-score";

        score.textContent =
            (player.score || 0) + " Points";

        card.append(rank, name, score);

        scoreboardArea.appendChild(card);

    });

}


// ======================================
// 12. DISPLAY GAME
// ======================================

function renderGame() {

    if (!gameState) return;

    renderScoreboard();

    const currentPlayer =
        gameState.players[gameState.currentPlayerIndex];

    if (!currentPlayer) {

        if (gameState.gameOver && gameState.winner) {
            showWinnerScreen(gameState.winner);
        }

        return;

    }

    turnText.textContent =
        currentPlayer.computer
            ? "🤖 " + currentPlayer.name + "'s Turn"
            : "🎮 " + currentPlayer.name + "'s Turn";

    myPlayerName.textContent = currentPlayer.name;

    const currentColor =
        document.getElementById("currentColor");

    if (currentColor) {

        currentColor.textContent =
            "Active Color: " + gameState.activeColor;

    }

    opponentsArea.innerHTML = "";

    gameState.players.forEach((player, index) => {

        if (index === gameState.currentPlayerIndex) return;

        const opponent = document.createElement("div");

        opponent.className = "opponent-card";

        opponent.innerHTML = `

            <h3>👤 ${escapeHTML(player.name)}</h3>

            <p>${player.computer ? "🤖 Computer" : "🎮 Human"}</p>

            <p>🃏 ${player.cardCount} Cards</p>

        `;

        opponentsArea.appendChild(opponent);

    });

    myCards.innerHTML = "";

    currentPlayer.hand.forEach((card, index) => {

        const cardElement =
            document.createElement("button");

        cardElement.type = "button";

        cardElement.className =
            "playing-card " + card.color.toLowerCase();

        cardElement.innerHTML = `

            <span class="card-symbol">
                ${getCardSymbol(card.value)}
            </span>

            <span class="card-label">
                ${escapeHTML(card.value)}
            </span>

        `;

        cardElement.disabled =
            isBusy ||
            currentPlayer.computer ||
            gameState.gameOver;

        cardElement.addEventListener("click", function() {

            playSelectedCard(index + 1);

        });

        myCards.appendChild(cardElement);

    });

    drawBtn.disabled =
        isBusy ||
        currentPlayer.computer ||
        gameState.gameOver;

    unoBtn.disabled =
        isBusy ||
        currentPlayer.computer ||
        gameState.gameOver;

    if (gameState.gameOver && gameState.winner) {

        showWinnerScreen(gameState.winner);

    }

}


// ======================================
// 13. PLAY SELECTED CARD
// ======================================

async function playSelectedCard(position) {

    if (isBusy || !gameState || gameState.gameOver) return;

    const currentPlayer =
        gameState.players[gameState.currentPlayerIndex];

    if (!currentPlayer || currentPlayer.computer) return;

    const selectedCard = currentPlayer.hand[position - 1];

    if (!selectedCard) return;

    let chosenColor = "";

    if (selectedCard.color === "Wild") {

        const choice = prompt(
            "Choose a color:\n1. Red\n2. Blue\n3. Green\n4. Yellow"
        );

        if (!choice) return;

        const colors = {
            "1": "Red",
            "2": "Blue",
            "3": "Green",
            "4": "Yellow"
        };

        chosenColor =
            colors[choice.trim()] || choice.trim();

        const validColors = [
            "Red",
            "Blue",
            "Green",
            "Yellow"
        ];

        chosenColor =
            validColors.find(
                color => color.toLowerCase() === chosenColor.toLowerCase()
            );

        if (!chosenColor) {

            showGameMessage("Please choose a valid color.");

            return;

        }

    }

    try {

        isBusy = true;

        renderGame();

        const data = await sendCommand({

            action: "play",

            position: position,

            color: chosenColor

        });

        gameState = data.state;

        // HUMAN CARD SOUND

        playCardSound();

        if (
            selectedCard.value === "Skip" ||
            selectedCard.value === "Reverse" ||
            selectedCard.value === "Draw Two" ||
            selectedCard.value === "Wild" ||
            selectedCard.value === "Wild Draw Four"
        ) {

            playSpecialSound(selectedCard.value);

        }

        renderGame();

        if (!gameState.gameOver) {

            showGameMessage(
                "You played " + selectedCard.value + "!",
                "success"
            );

        }

    }

    catch (error) {

        showGameMessage(error.message);

    }

    finally {

        isBusy = false;

        renderGame();

        startComputerIfNeeded();

    }

}


// ======================================
// 14. DRAW CARD
// ======================================

drawBtn.addEventListener("click", async function() {

    if (isBusy || !gameState || gameState.gameOver) return;

    const currentPlayer =
        gameState.players[gameState.currentPlayerIndex];

    if (!currentPlayer || currentPlayer.computer) return;

    try {

        isBusy = true;

        renderGame();

        const data = await sendCommand({

            action: "draw"

        });

        gameState = data.state;

        // HUMAN DRAW SOUND

        playDrawSound();

        renderGame();

        showGameMessage(
            currentPlayer.name + " drew a card!",
            "success"
        );

    }

    catch (error) {

        showGameMessage(error.message);

    }

    finally {

        isBusy = false;

        renderGame();

        startComputerIfNeeded();

    }

});


// ======================================
// 15. UNO BUTTON
// ======================================

unoBtn.addEventListener("click", function() {

    if (isBusy || !gameState || gameState.gameOver) return;

    const currentPlayer =
        gameState.players[gameState.currentPlayerIndex];

    if (!currentPlayer || currentPlayer.computer) return;

    if (currentPlayer.hand.length === 1) {

        playUnoSound();

        showGameMessage(
            currentPlayer.name + " says UNO! 🎉",
            "success"
        );

    }

    else {

        showGameMessage(
            "You can call UNO when you have one card left!",
            "warning"
        );

    }

});


// ======================================
// 16. EXIT GAME
// ======================================

exitBtn.addEventListener("click", function() {

    const confirmExit = confirm(
        "Are you sure you want to leave the game?"
    );

    if (!confirmExit) return;

    gameScreen.classList.add("hidden");
    homeScreen.classList.remove("hidden");

    gameState = null;
    players = [];

});


// ======================================
// 17. RULES BUTTON
// ======================================

rulesBtn.addEventListener("click", function() {

    alert(

        "🎴 UNO: LOOP & PLAY - RULES\n\n" +

        "1. Match the top card by color or number.\n\n" +

        "2. You can also play a Wild card anytime.\n\n" +

        "3. Skip skips the next player's turn.\n\n" +

        "4. Reverse changes the playing direction.\n\n" +

        "5. Draw Two makes the next player draw cards.\n\n" +

        "6. Wild Draw Four changes color and makes the next player draw.\n\n" +

        "7. The first player to finish all cards wins!\n\n" +

        "8. Press UNO when you have one card left."

    );

});


// ======================================
// 18. HELPER FUNCTION
// ======================================

function escapeHTML(value) {

    return String(value).replace(/[&<>"']/g, function(character) {

        const entities = {

            "&": "&amp;",
            "<": "&lt;",
            ">": "&gt;",
            '"': "&quot;",
            "'": "&#039;"

        };

        return entities[character];

    });

}


// ======================================
// 19. INITIALIZE GAME
// ======================================

createPlayerFields();

console.log("UNO: LOOP & PLAY loaded successfully with sound effects!");
