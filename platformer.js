const startButton = document.getElementById("start-button");
const stopButton = document.getElementById("stop-button");
const player = document.getElementById("player");
const scoreDisplay = document.getElementById("score");
const enemyLayer = document.getElementById("enemy-layer");

const game = {
  score: 0,
  running: false,
  playerX: 20,
  playerY: 0,
  playerWidth: 96,
  playerHeight: 96,
  jumpVelocity: 0,
  gravity: 0.8,
  isJumping: false,
  extraJumps: 1,
  moveLeft: false,
  moveRight: false,
  moveSpeed: 4.5,
  enemyTimer: 0,
  enemyInterval: 1200,
  pointTimer: 0,
  pointInterval: 1600,
  difficulty: 1,
  enemies: [],
  points: []
};

function updateScore() {
  scoreDisplay.textContent = "Score: " + game.score;
}

function updateDifficulty() {
  game.difficulty = 1 + Math.min(game.score / 80, 5);
  game.enemyInterval = Math.max(500, 1200 - (game.difficulty - 1) * 180);
  game.pointInterval = Math.max(900, 1600 - (game.difficulty - 1) * 200);
}

function resetGame() {
  game.score = 0;
  game.running = false;
  game.playerX = 20;
  game.playerY = 0;
  game.jumpVelocity = 0;
  game.isJumping = false;
  game.extraJumps = 1;
  game.enemyTimer = 0;
  game.pointTimer = 0;
  game.enemyInterval = 1200;
  game.pointInterval = 1600;
  game.difficulty = 1;
  game.enemies.forEach((enemy) => enemy.element.remove());
  game.enemies = [];
  game.points.forEach((point) => point.element.remove());
  game.points = [];

  player.style.left = game.playerX + "px";
  player.style.bottom = "56px";
  updateScore();
}

function createPoint() {
  const point = document.createElement("div");
  point.className = "point";

  const size = 18 + Math.random() * 12;
  point.style.width = size + "px";
  point.style.height = size + "px";
  point.style.left = "100%";
  point.style.bottom = (72 + Math.random() * 100) + "px";

  enemyLayer.appendChild(point);

  game.points.push({
    element: point,
    x: window.innerWidth,
    y: 72 + Math.random() * 100,
    size,
    speed: 2.2 + Math.random() * 1.5
  });
}

function createEnemy() {
  const enemy = document.createElement("div");
  enemy.className = "enemy";

  const size = 26 + Math.random() * 18;
  enemy.style.width = size + "px";
  enemy.style.height = size + "px";

  enemy.style.left = "100%";
  enemy.style.bottom = "46px";

  enemyLayer.appendChild(enemy);

  const speedBoost = (game.difficulty - 1) * 0.75;

  game.enemies.push({
    element: enemy,
    x: window.innerWidth,
    y: 46,
    size,
    speed: (2 + Math.random() * 1.5) + speedBoost
  });
}

function playerCollidesWithEnemy(playerBox, enemyBox) {
  const padding = 8;
  return (
    playerBox.left + padding < enemyBox.right &&
    playerBox.right - padding > enemyBox.left &&
    playerBox.top + padding < enemyBox.bottom &&
    playerBox.bottom - padding > enemyBox.top
  );
}

function hitEnemy() {
  if (!game.running) return;

  game.score = Math.max(0, game.score - 15);
  updateScore();
}

function updatePlayer() {
  if (game.moveLeft) {
    game.playerX -= game.moveSpeed;
  }

  if (game.moveRight) {
    game.playerX += game.moveSpeed;
  }

  game.playerX = Math.max(0, Math.min(game.playerX, window.innerWidth - game.playerWidth));

  const movingLeft = game.moveLeft && !game.moveRight;
  const movingRight = game.moveRight && !game.moveLeft;
  player.classList.toggle("is-left", movingLeft);
  player.classList.toggle("is-right", movingRight);

  if (!movingLeft && !movingRight) {
    player.classList.remove("is-left", "is-right");
  }

  if (game.isJumping) {
    game.jumpVelocity -= game.gravity;
    game.playerY += game.jumpVelocity;

    if (game.playerY <= 0) {
      game.playerY = 0;
      game.jumpVelocity = 0;
      game.isJumping = false;
      game.extraJumps = 1;
    }
  }

  const playerBottom = 56 + game.playerY;
  player.style.left = game.playerX + "px";
  player.style.bottom = playerBottom + "px";
}

function updateEnemies() {
  const playerBox = {
    left: game.playerX + 8,
    top: 56 + game.playerY + 8,
    right: game.playerX + game.playerWidth - 8,
    bottom: 56 + game.playerY + game.playerHeight - 8
  };

  for (let i = game.enemies.length - 1; i >= 0; i--) {
    const enemy = game.enemies[i];
    enemy.x -= enemy.speed;
    enemy.element.style.left = enemy.x + "px";

    const enemyBox = {
      left: enemy.x + 4,
      top: enemy.y + 4,
      right: enemy.x + enemy.size - 4,
      bottom: enemy.y + enemy.size - 4
    };

    if (playerCollidesWithEnemy(playerBox, enemyBox)) {
      hitEnemy();
      enemy.element.remove();
      game.enemies.splice(i, 1);
      continue;
    }

    if (enemy.x + enemy.size < 0) {
      enemy.element.remove();
      game.enemies.splice(i, 1);
    }
  }
}

function updatePoints() {
  const playerBox = {
    left: game.playerX + 10,
    top: 56 + game.playerY + 10,
    right: game.playerX + game.playerWidth - 10,
    bottom: 56 + game.playerY + game.playerHeight - 10
  };

  for (let i = game.points.length - 1; i >= 0; i--) {
    const point = game.points[i];
    point.x -= point.speed + (game.difficulty - 1) * 0.4;
    point.element.style.left = point.x + "px";
    point.element.style.bottom = point.y + "px";

    const pointBox = {
      left: point.x + 4,
      top: point.y + 4,
      right: point.x + point.size - 4,
      bottom: point.y + point.size - 4
    };

    if (playerCollidesWithEnemy(playerBox, pointBox)) {
      game.score += 10;
      updateScore();
      point.element.remove();
      game.points.splice(i, 1);
      continue;
    }

    if (point.x + point.size < 0) {
      point.element.remove();
      game.points.splice(i, 1);
    }
  }
}

function gameLoop() {
  if (!game.running) return;

  updatePlayer();
  updateDifficulty();
  updateEnemies();
  updatePoints();
  game.enemyTimer += 16;
  game.pointTimer += 16;

  if (game.enemyTimer >= game.enemyInterval) {
    createEnemy();
    game.enemyTimer = 0;
  }

  if (game.pointTimer >= game.pointInterval) {
    createPoint();
    game.pointTimer = 0;
    game.pointInterval = 1800 + Math.random() * 1500;
  }

  requestAnimationFrame(gameLoop);
}

function startGame() {
  if (game.running) return;

  resetGame();
  game.running = true;
  startButton.style.display = "none";
  stopButton.style.display = "block";
  requestAnimationFrame(gameLoop);
}

function stopGame() {
  game.running = false;
  stopButton.style.display = "none";
  startButton.style.display = "block";
}

window.addEventListener("keydown", (event) => {
  if (event.code === "KeyA") {
    event.preventDefault();
    game.moveLeft = true;
  }

  if (event.code === "KeyD") {
    event.preventDefault();
    game.moveRight = true;
  }

  if (event.code === "Space" || event.code === "KeyW") {
    event.preventDefault();
    if (game.running) {
      if (!game.isJumping) {
        game.isJumping = true;
        game.jumpVelocity = 14;
        game.extraJumps = 1;
      } else if (game.extraJumps > 0) {
        game.jumpVelocity = 12;
        game.playerY += 2;
        game.extraJumps -= 1;
      }
    }
  }
});

window.addEventListener("keyup", (event) => {
  if (event.code === "KeyA") {
    game.moveLeft = false;
  }

  if (event.code === "KeyD") {
    game.moveRight = false;
  }
});

startButton.addEventListener("click", startGame);
stopButton.addEventListener("click", stopGame);
resetGame();
