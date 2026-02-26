#include <stdio.h>
#include <time.h>
#include <math.h>
#include "raylib.h"

const int width = 600;
const int height = 600;

const float xCenter = width/2;
const float yCenter = height/2;
const Vector2 center = {xCenter, yCenter};

const float clockRadius = height*0.4;
const float hourHandLength = clockRadius * 0.5;
const float minuteHandLength = clockRadius * 0.75;
const float secondHandLength = clockRadius * 0.8;



void DrawSecondHand(struct tm* t) {

  float alpha_deg = ((float) (t->tm_sec)) * 6;

  float x_outer = center.x + secondHandLength * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - secondHandLength * cosf(alpha_deg * DEG2RAD);
  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 2, GOLD);

}


void DrawMinuteHand(struct tm* t) {
  float second_alpha_progress = ( (float)(t->tm_sec)) / 60.0;
  float alpha_deg =((float) (t->tm_min))* 6 + 6.0 * second_alpha_progress;

  float x_outer = center.x + minuteHandLength * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - hourHandLength * cosf(alpha_deg * DEG2RAD);
  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 6, BLUE);

}


void DrawHourHand(struct tm *t) {

  // OS time on 24 hours 
  int hour = t->tm_hour;
  if (t->tm_hour > 12) {
    t->tm_hour -= 12;
  }
  
  float minute_alpha_progress = (t->tm_min) / 60.0;
  float alpha_deg =((float) (t->tm_hour % 12))* 30 + 30.0 * minute_alpha_progress;

  printf("Current hour=%d, Computed=%d, minutes=%d,  current alpha_deg=%f, minute_alpha_progress=%f \n", t->tm_hour, hour, t->tm_min, alpha_deg, minute_alpha_progress);
  float x_outer = center.x + hourHandLength * sinf(alpha_deg * DEG2RAD);
  float y_outer = center.y - hourHandLength * cosf(alpha_deg * DEG2RAD);
  Vector2 outer = {x_outer, y_outer};

  DrawLineEx(center, outer, 8, RED);
}

void DrawMinutesMarkers() {
  float alpha_deg = 0;
  for (int i=0; i<60; i++) {

    float outerPositionPercentage = 0.98;
    float innerPositionPercentage = 0.98 - (i%5 == 0 ? 0.12 : 0.08);

    float x_inner = center.x + clockRadius*innerPositionPercentage * sinf(alpha_deg * DEG2RAD);
    float y_inner = center.x + clockRadius*innerPositionPercentage * cosf(alpha_deg * DEG2RAD);
    Vector2 inner = {x_inner, y_inner};

    float x_outer = center.x + clockRadius*outerPositionPercentage * sinf(alpha_deg * DEG2RAD);
    float y_outer = center.y + clockRadius*outerPositionPercentage * cosf(alpha_deg * DEG2RAD);
    Vector2 outer = {x_outer, y_outer};

    DrawLineEx(inner, outer, 3, GRAY);
    alpha_deg += 360/60;
    // DrawRectangle(x, y, 4, 4, RED);

  }

}


int main() {

  time_t now = time(NULL);
  char *now_str = ctime(&now);


  struct tm *t = localtime(&now);

  InitWindow(width, height, "CLOCK");

  


  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    now = time(NULL);
    t = localtime(&now);
    BeginDrawing();
      ClearBackground(BLACK);
      DrawCircleV(center, clockRadius, RAYWHITE);
      DrawMinutesMarkers();
      DrawHourHand(t);
      DrawMinuteHand(t);
      DrawSecondHand(t);

    EndDrawing();
  
  }
  printf("Now: %s\n", now_str);
  return 0; 
}
