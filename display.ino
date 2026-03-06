
void drawHeader(const char* title, uint16_t color) {
  tft.fillRect(0, 0, 320, 32, HEADER_COLOR);
  tft.fillRect(0, 30, 320, 2, color);   // Accent line
  tft.setTextColor(TEXT_COLOR, HEADER_COLOR);
  tft.drawCentreString(title, 160, 8, 2);
}

void drawFooter(const char* msg, uint16_t color) {
  tft.fillRect(0, 210, 320, 30, BG_COLOR);
  tft.setTextColor(color, BG_COLOR);
  tft.drawCentreString(msg, 160, 218, 2);
}

void drawCard(int x, int y, int w, int h) {
  tft.fillRoundRect(x, y, w, h, 8, CARD_BG);
  tft.drawRoundRect(x, y, w, h, 8, PRIMARY);
}

/* ================= UI SCREENS ================= */



void drawProgressBar(int percent) {
  tft.fillRoundRect(50, 150, 220, 16, 8, BAR_BG);

  uint16_t barColor = SUCCESS;
  if (percent < 40) barColor = WARNING;
  if (percent < 15) barColor = ERROR_COLOR;

  int fillWidth = (percent * 216) / 100;
  tft.fillRoundRect(52, 152, fillWidth, 12, 6, barColor);

  tft.setTextColor(TEXT_COLOR, BG_COLOR);
  tft.drawCentreString(String(percent) + "%", 160, 175, 2);
}

void showTokenShiftUI(int loading_state) {
  drawHeader("TOKEN MANAGEMENT", ACCENT);

  drawCard(20, 45, 280, 155);

  tft.setTextColor(TEXT_COLOR, CARD_BG);
  tft.drawCentreString("Loading Next Token", 160, 70, 4);

  tft.setTextColor(SUB_TEXT, CARD_BG);
  tft.drawCentreString("Authorizing access", 160, 105, 2);

  drawProgressBar(loading_state);
}
void showTokenInfoCard(uint32_t tokenId, uint32_t counter) {
  char tokenStr[12];
  char counterStr[12];

  snprintf(tokenStr, sizeof(tokenStr), "%lu", tokenId);
  snprintf(counterStr, sizeof(counterStr), "%lu", counter);
  // Main container
  drawHeader("TOKEN MANAGEMENT", ACCENT);
  drawCard(20, 45, 280, 155);

  // Counter label
  tft.setTextColor(PRIMARY, CARD_BG);
  tft.drawCentreString("COUNTER", 160, 60, 2);

  // Divider line
  tft.drawFastHLine(80, 75, 160, SUB_TEXT);

  // Counter ID
  tft.setTextColor(TEXT_COLOR, CARD_BG);
  tft.drawCentreString(counterStr, 160, 90, 4);

  // Token label
  tft.setTextColor(PRIMARY, CARD_BG);
  tft.drawCentreString("ACTIVE TOKEN", 160, 120, 2);

  // Counter divider
  tft.drawFastHLine(80, 135, 160, SUB_TEXT);

  // token number
  tft.setTextColor(TEXT_COLOR, CARD_BG);
  tft.drawCentreString(tokenStr, 160, 150, 4);
}



void showErrorUI(const char* errorMsg) {
  tft.fillScreen(BG_COLOR);
  drawHeader("SYSTEM FAULT", ERROR_COLOR);

  drawCard(20, 45, 280, 155);

  tft.setTextColor(ERROR_COLOR, CARD_BG);
  tft.drawCentreString("!", 160, 55, 7);

  tft.setTextColor(TEXT_COLOR, CARD_BG);
  tft.drawCentreString(errorMsg, 160, 120, 2);

  tft.setTextColor(SUB_TEXT, CARD_BG);
  tft.drawCentreString("Check WiFi or reboot device", 160, 150, 2);

  drawFooter("Error Code: NET-01", ERROR_COLOR);
}

void session_ended() {
  tft.fillScreen(BG_COLOR);
  drawHeader("SESSION ENDED", ERROR_COLOR);

  drawCard(20, 45, 280, 155);

  tft.setTextColor(ERROR_COLOR, CARD_BG);
  tft.drawCentreString("!", 160, 55, 7);

  tft.setTextColor(TEXT_COLOR, CARD_BG);
  tft.drawCentreString("Session ended", 160, 120, 2);

  tft.setTextColor(SUB_TEXT, CARD_BG);
  tft.drawCentreString("click start for a new session", 160, 150, 2);

  drawFooter("...", ERROR_COLOR);
}

void showWiFiStatusUI(bool connected) {
  if (connected) {
    // Optional: very subtle confirmation page
    tft.fillScreen(BG_COLOR);
    drawHeader("NETWORK STATUS", SUCCESS);

    drawCard(20, 60, 280, 120);

    tft.setTextColor(SUCCESS, CARD_BG);
    tft.drawCentreString("WiFi Connected", 160, 95, 4);

    tft.setTextColor(SUB_TEXT, CARD_BG);
    tft.drawCentreString("Network stable", 160, 125, 2);

    drawFooter("Online Mode", SUCCESS);
    delay(1500);   // Show briefly, then return
  }
  // If connected and you want NOTHING → simply don't call this function
}
