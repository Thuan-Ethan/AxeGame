#include "raylib.h"
#include <iostream>

#pragma region imgui
#include "imgui.h"
#include "rlImGui.h"
#include "imguiThemes.h"
#pragma endregion

Vector2 position = { 300, 300 };

void Movement(float dt) {
	Vector2 direct = { 0, 0 };
	float speed = 200.0f;

	if (IsKeyDown(KEY_W)) {
		direct.y -= 1;
	}
	if (IsKeyDown(KEY_S)) {
		direct.y += 1;
	}
	if (IsKeyDown(KEY_A)) {
		direct.x -= 1;
	}
	if (IsKeyDown(KEY_D)) {
		direct.x += 1;
	}

	// Normalize direction để tránh di chuyển nhanh hơn khi đi chéo
	if (direct.x != 0.0f || direct.y != 0.0f)
	{
		float length = sqrtf(
			direct.x * direct.x +
			direct.y * direct.y
		);

		direct.x /= length;
		direct.y /= length;
	}

	// Update Position
	position.x += direct.x * speed * dt;
	position.y += direct.y * speed * dt;
}

void update() {
	float dt = GetFrameTime();
	Movement(dt);
}

int main() {
	int width = 800;
	int height = 600;

	InitWindow(width, height, "Axe Game Window");
	SetWindowState(FLAG_WINDOW_RESIZABLE);
	MaximizeWindow();

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);

		update();

		DrawText("Hello World", 10, 10, 20, DARKGRAY);
		DrawCircle(position.x, position.y, 25, BLUE);

		EndDrawing();
	}

	CloseWindow();

	return 0;
}

