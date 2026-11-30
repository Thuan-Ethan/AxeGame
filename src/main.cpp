#include "raylib.h"
#include <iostream>

#pragma region imgui
#include "imgui.h"
#include "rlImGui.h"
#include "imguiThemes.h"
#pragma endregion

Vector2 position = { 100, 300 };

void Movement(float dt) {
	Vector2 direct = { 0, 0 };
	float speed = 300.0f;
	float radius = 25.0f;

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

	// Get current window dimensions
	float windowWidth = (float)GetScreenWidth();
	float windowHeight = (float)GetScreenHeight();

	// Calculate the boundaries based on the radius of the circle
	float minX = radius;
	float maxX = windowWidth - radius;
	float minY = radius;
	float maxY = windowHeight - radius;

	// Clamp position to stay within window bounds
	position.x = fmaxf(minX, fminf(maxX, position.x));
	position.y = fmaxf(minY, fminf(maxY, position.y));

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

	const float axeSize = 50.0f;
	const float axeSpeed = 300.0f;

	float axeX = 400.0f;
	float axeY = 0.0f;

	int direction = 5; 

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RAYWHITE);

		update();

		DrawText("Hello World", 10, 10, 20, DARKGRAY);
		DrawCircle(position.x, position.y, 25, BLUE);

		// Draw axe
		DrawRectangle(axeX, axeY, axeSize, axeSize, RED);

		float dt = GetFrameTime();

		float windowWidth = (float)GetScreenWidth();
		float windowHeight = (float)GetScreenHeight();

		// Update axe position
		axeY += direction; // Move axe downwards

		// Check bottom boundary
		if (axeY + axeSize >= windowHeight) {
			axeY = windowHeight - axeSize; // Clamp to bottom
			direction = -direction; // Reverse direction
		}

		// Check top boundary
		if (axeY <= 0.0f) {
			axeY = 0.0f;
			direction = 10.0f;
		}

		EndDrawing();
	}

	CloseWindow();

	return 0;
}

