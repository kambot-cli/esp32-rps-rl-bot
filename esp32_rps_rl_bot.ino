#include <BitBang_LiquidCrystal_I2C.h>

// I2C LCD at 0x27, 16x2 chars, SDA on GPIO 21, SCL on GPIO 22
LiquidCrystal_I2C lcd(0x27, 16, 2, 21, 22);

// Active-low tactile buttons (internal pull-ups enabled)
const int BTN_ROCK     = 14;
const int BTN_SCISSORS = 27;
const int BTN_PAPER    = 26;

const int ROCK     = 0;
const int PAPER    = 1;
const int SCISSORS = 2;

const char* moveNames[3] = {"Rock ", "Paper", "Sciss"};

// 9 states encode (lastPlayerMove * 3 + lastBotMove) across 3 possible actions
float Q[9][3] = {0};
float alpha   = 0.35; // Q-value step size
float epsilon = 0.15; // Random exploration probability

int currentState = 0;
bool firstRound  = true;

int playerScore = 0;
int botScore    = 0;

float getReward(int botMove, int playerMove) {
  if (botMove == playerMove) return 0.0;
  if ((botMove == ROCK && playerMove == SCISSORS) ||
      (botMove == PAPER && playerMove == ROCK) ||
      (botMove == SCISSORS && playerMove == PAPER)) {
    return 1.0;
  }
  return -1.0;
}

// Epsilon-greedy action selection with random tie-breaking
int chooseBotMove(int state) {
  if (firstRound || random(100) < (int)(epsilon * 100)) {
    return random(0, 3);
  }

  float maxQ = Q[state][0];
  int bestMoves[3];
  int bestCount = 0;

  for (int a = 0; a < 3; a++) {
    if (Q[state][a] > maxQ) {
      maxQ = Q[state][a];
      bestCount = 0;
      bestMoves[bestCount++] = a;
    } else if (Q[state][a] == maxQ) {
      bestMoves[bestCount++] = a;
    }
  }
  return bestMoves[random(0, bestCount)];
}

// Blocks until a debounced press-and-release cycle finishes
int waitForPlayerMove() {
  while (true) {
    int move = -1;
    if (digitalRead(BTN_ROCK) == LOW)          move = ROCK;
    else if (digitalRead(BTN_SCISSORS) == LOW) move = SCISSORS;
    else if (digitalRead(BTN_PAPER) == LOW)    move = PAPER;

    if (move != -1) {
      delay(30);
      while (digitalRead(BTN_ROCK) == LOW ||
             digitalRead(BTN_SCISSORS) == LOW ||
             digitalRead(BTN_PAPER) == LOW) {
        delay(10);
      }
      return move;
    }
    delay(10);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BTN_ROCK, INPUT_PULLUP);
  pinMode(BTN_SCISSORS, INPUT_PULLUP);
  pinMode(BTN_PAPER, INPUT_PULLUP);

  lcd.begin();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("RPS RL Bot Ready");
  lcd.setCursor(0, 1);
  lcd.print("Press any button");

  // Use human reaction timing on the first press to seed the RNG
  waitForPlayerMove();
  randomSeed(micros());
}

void loop() {
  // Commit to a move before the player inputs theirs
  int botMove = chooseBotMove(currentState);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Get Ready...");
  for (int i = 3; i >= 1; i--) {
    lcd.setCursor(0, 1);
    lcd.print("      ");
    lcd.print(i);
    lcd.print("...      ");
    delay(450);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SHOOT! Pick move");
  lcd.setCursor(0, 1);
  lcd.print("1:Rck 2:Sci 3:Pp");

  int playerMove = waitForPlayerMove();

  float reward = getReward(botMove, playerMove);
  if (reward > 0)      botScore++;
  else if (reward < 0) playerScore++;

  // Update all action values for the previous state using observed player move
  if (!firstRound) {
    for (int a = 0; a < 3; a++) {
      float r = getReward(a, playerMove);
      Q[currentState][a] += alpha * (r - Q[currentState][a]);
    }
  }
  firstRound = false;
  currentState = playerMove * 3 + botMove;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("U:");
  lcd.print(moveNames[playerMove]);
  lcd.print(" AI:");
  lcd.print(moveNames[botMove]);

  lcd.setCursor(0, 1);
  if (reward > 0)      lcd.print("AI WINS!  ");
  else if (reward < 0) lcd.print("YOU WIN!  ");
  else                 lcd.print("DRAW!     ");

  lcd.print(playerScore);
  lcd.print("-");
  lcd.print(botScore);

  delay(2200);
}
