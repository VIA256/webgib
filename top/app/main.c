#include <raylib.h>

int main()
{
	InitWindow(640, 480, "webgib");
	SetTargetFPS(60);
	while(!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground( (Color){180, 45, 90} );
		EndDrawing();
	}
	CloseWindow();
	return 0;
}