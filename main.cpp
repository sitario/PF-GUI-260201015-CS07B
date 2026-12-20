#include "raylib.h"
#include <string>
using namespace std;

const int GRID = 24;
const int CELL = 18;
const int COLORS = 10;

// 2D array that stores the pixel artwork (each number is a color code)
int art[GRID][GRID] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0},
        {0,0,1,4,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,4,1,0,0},
        {0,0,1,4,2,1,0,0,0,0,0,0,0,0,0,0,0,0,1,2,4,1,0,0},
        {0,0,1,4,2,2,1,1,1,1,1,1,1,1,1,1,1,1,2,2,4,1,0,0},
        {0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0},
        {0,1,2,2,2,2,2,2,3,2,2,3,3,2,2,3,2,2,2,2,2,2,1,0},
        {0,1,2,2,2,2,2,2,2,3,2,3,3,2,3,2,2,2,2,2,2,2,1,0},
        {0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
        {0,1,2,2,5,5,2,2,2,2,2,2,2,2,2,2,2,2,5,5,2,2,1,0},
        {0,1,2,2,5,1,2,2,2,2,2,2,2,2,2,2,2,2,1,5,2,2,1,0},
        {0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
        {0,1,2,2,2,2,2,2,2,6,6,6,6,6,6,2,2,2,2,2,2,2,1,0},
        {0,1,2,2,2,2,2,2,6,6,6,6,6,6,6,6,2,2,2,2,2,2,1,0},
        {9,9,1,2,2,2,2,6,6,6,6,4,4,6,6,6,6,2,2,2,2,1,9,9},
        {0,0,1,2,2,2,2,6,6,6,6,1,1,6,6,6,6,2,2,2,2,1,0,0},
        {9,9,1,2,2,2,2,2,6,6,6,6,6,6,6,6,2,2,2,2,2,1,9,9},
        {0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0},
        {0,0,0,0,1,1,1,7,7,7,7,7,7,7,7,7,7,1,1,1,0,0,0,0},
        {0,0,0,0,0,0,1,7,7,7,7,8,8,7,7,7,7,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

// 1D array with the name of every color code
string colorNames[COLORS] = {"Background", "Black Outline", "Orange Fur", "Dark Stripe", "Pink",
                             "Green Eye", "White", "Red Collar", "Gold Bell", "Gray Whisker"};

// switch-based mapper: color code -> Raylib Color
Color getColor(int code)
{
    switch (code)
    {
        case 0: return Color{30, 34, 56, 255};
        case 1: return Color{25, 20, 30, 255};
        case 2: return Color{240, 140, 40, 255};
        case 3: return Color{190, 90, 20, 255};
        case 4: return Color{250, 150, 170, 255};
        case 5: return Color{80, 200, 90, 255};
        case 6: return Color{250, 245, 235, 255};
        case 7: return Color{210, 40, 50, 255};
        case 8: return Color{250, 210, 40, 255};
        case 9: return Color{170, 175, 185, 255};
        default: return MAGENTA;
    }
}

// draws a box with a border of the given thickness
void drawBox(int x, int y, int w, int h, int thick, Color border)
{
    for (int t = 0; t < thick; t++)
    {
        DrawRectangleLines(x + t, y + t, w - 2 * t, h - 2 * t, border);
    }
}

int main()
{
    const int WIN_W = 900;
    const int WIN_H = 660;

    string title = "Ginger Cat";
    string theme = "Theme: Pixel Pets";
    string name = "Areeb Abid";
    string regNo = "260201015";
    string section = "CS-07B";
    string cardLabel = "Pixel Art Gallery Card";

    // count every color dynamically by scanning the 2D array
    int counts[COLORS];
    for (int i = 0; i < COLORS; i++)
    {
        counts[i] = 0;
    }
    for (int r = 0; r < GRID; r++)
    {
        for (int c = 0; c < GRID; c++)
        {
            counts[art[r][c]]++;
        }
    }
    int totalCells = GRID * GRID;
    int artworkPixels = totalCells - counts[0];
    int colorsUsed = 0;
    for (int i = 0; i < COLORS; i++)
    {
        if (counts[i] > 0)
        {
            colorsUsed++;
        }
    }

    InitWindow(WIN_W, WIN_H, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{238, 232, 220, 255});

        // Box 1: outer frame (10 px margin, 15 px padding inside)
        drawBox(10, 10, WIN_W - 20, WIN_H - 20, 3, Color{40, 40, 60, 255});

        // Box 2: header (top)
        drawBox(25, 25, 850, 70, 2, Color{40, 40, 60, 255});
        DrawText(title.c_str(), 45, 35, 34, Color{40, 40, 60, 255});
        DrawText(theme.c_str(), 45, 72, 18, Color{110, 110, 130, 255});

        // Box 3: pixel art canvas (left), 14 px padding around the grid
        drawBox(25, 105, 460, 460, 2, Color{40, 40, 60, 255});
        for (int r = 0; r < GRID; r++)
        {
            for (int c = 0; c < GRID; c++)
            {
                int x = 25 + 14 + c * CELL;
                int y = 105 + 14 + r * CELL;
                DrawRectangle(x, y, CELL, CELL, getColor(art[r][c]));
                DrawRectangleLines(x, y, CELL, CELL, Color{0, 0, 0, 70});
            }
        }

        // Box 4: legend and stats (right)
        drawBox(495, 105, 380, 460, 2, Color{40, 40, 60, 255});
        DrawText("Color Legend", 515, 120, 22, Color{40, 40, 60, 255});
        for (int i = 0; i < COLORS; i++)
        {
            int y = 155 + i * 27;
            DrawRectangle(515, y, 20, 20, getColor(i));
            DrawRectangleLines(515, y, 20, 20, Color{40, 40, 60, 255});
            string line = to_string(i) + "  " + colorNames[i];
            DrawText(line.c_str(), 548, y + 2, 17, Color{40, 40, 60, 255});
            string count = to_string(counts[i]) + " px";
            DrawText(count.c_str(), 780, y + 2, 17, Color{40, 40, 60, 255});
        }
        DrawLine(515, 435, 855, 435, Color{40, 40, 60, 255});
        DrawText("Summary", 515, 445, 20, Color{40, 40, 60, 255});
        string s1 = "Total Cells: " + to_string(totalCells);
        string s2 = "Artwork Pixels: " + to_string(artworkPixels);
        string s3 = "Colors Used: " + to_string(colorsUsed);
        DrawText(s1.c_str(), 515, 475, 18, Color{40, 40, 60, 255});
        DrawText(s2.c_str(), 515, 500, 18, Color{40, 40, 60, 255});
        DrawText(s3.c_str(), 515, 525, 18, Color{40, 40, 60, 255});

        // Box 5: footer (bottom)
        drawBox(25, 575, 850, 60, 2, Color{40, 40, 60, 255});
        string footer = "Name: " + name + "   |   Reg No: " + regNo + "   |   Section: " + section;
        DrawText(footer.c_str(), 45, 585, 19, Color{40, 40, 60, 255});
        DrawText(cardLabel.c_str(), 45, 609, 16, Color{110, 110, 130, 255});

        EndDrawing();
#ifdef PREVIEW
        static int f = 0;
        if (++f == 5) { TakeScreenshot("output.png"); break; }
#endif
    }
    CloseWindow();
    return 0;
}
