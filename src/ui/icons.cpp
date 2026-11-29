#include "icons.h"

#include <inkview.h>

#include <cmath>
#include <cstdlib>

namespace kn {

namespace {

const double PI = 3.14159265358979323846;
int stroke = 3;

void line(int x1, int y1, int x2, int y2, int color) {
    bool flat = std::abs(x2 - x1) >= std::abs(y2 - y1);
    for (int i = -stroke / 2; i <= stroke / 2; ++i) {
        if (flat)
            DrawLine(x1, y1 + i, x2, y2 + i, color);
        else
            DrawLine(x1 + i, y1, x2 + i, y2, color);
    }
}

void rect(int x, int y, int w, int h, int color) {
    for (int i = 0; i < stroke; ++i) DrawRect(x + i, y + i, w - 2 * i, h - 2 * i, color);
}

void circle(int cx, int cy, int r, int color) {
    for (int i = 0; i < stroke; ++i) DrawCircle(cx, cy, r - i, color);
}

void disc(int cx, int cy, int r, int color) {
    for (int dy = -r; dy <= r; ++dy) {
        int dx = static_cast<int>(std::sqrt(static_cast<double>(r * r - dy * dy)));
        DrawLine(cx - dx, cy + dy, cx + dx, cy + dy, color);
    }
}

void arrowDown(int cx, int top, int bottom, int wing, int color) {
    line(cx, top, cx, bottom, color);
    line(cx - wing, bottom - wing, cx, bottom, color);
    line(cx + wing, bottom - wing, cx, bottom, color);
}

}  // namespace

void drawIcon(Icon icon, int x, int y, int s, int color) {
    stroke = s / 14 < 2 ? 2 : s / 14;
    int cx = x + s / 2, cy = y + s / 2;
    switch (icon) {
        case Icon::None:
            break;
        case Icon::Books: {
            int w = s / 5, h = s * 3 / 4, base = y + s * 7 / 8;
            rect(x + s / 10, base - h, w, h, color);
            rect(x + s / 10 + w + s / 20, base - h * 5 / 6, w, h * 5 / 6, color);
            // a leaning book
            int lx = x + s / 10 + 2 * w + s / 8;
            line(lx, base, lx + w, base - h * 9 / 10, color);
            line(lx + w, base, lx + 2 * w, base - h * 9 / 10, color);
            line(lx + w, base - h * 9 / 10, lx + 2 * w, base - h * 9 / 10, color);
            line(lx, base, lx + w, base, color);
            break;
        }
        case Icon::Download:
            arrowDown(cx, y + s / 8, y + s * 5 / 8, s / 5, color);
            line(x + s / 8, y + s * 7 / 8, x + s * 7 / 8, y + s * 7 / 8, color);
            line(x + s / 8, y + s * 5 / 8, x + s / 8, y + s * 7 / 8, color);
            line(x + s * 7 / 8, y + s * 5 / 8, x + s * 7 / 8, y + s * 7 / 8, color);
            break;
        case Icon::Trash:
            line(x + s / 8, y + s / 4, x + s * 7 / 8, y + s / 4, color);
            line(x + s * 3 / 8, y + s / 8, x + s * 5 / 8, y + s / 8, color);
            rect(x + s / 4, y + s / 4, s / 2, s * 5 / 8, color);
            line(cx, y + s * 3 / 8, cx, y + s * 3 / 4, color);
            break;
        case Icon::Gear: {
            int r = s * 3 / 10;
            for (int k = 0; k < 8; ++k) {
                double a = k * PI / 4;
                int x1 = cx + static_cast<int>(std::cos(a) * r), y1 = cy + static_cast<int>(std::sin(a) * r);
                int x2 = cx + static_cast<int>(std::cos(a) * s * 0.46), y2 = cy + static_cast<int>(std::sin(a) * s * 0.46);
                int old = stroke;
                stroke = old * 2;
                line(x1, y1, x2, y2, color);
                stroke = old;
            }
            circle(cx, cy, r, color);
            circle(cx, cy, s / 8, color);
            break;
        }
        case Icon::Info:
            circle(cx, cy, s * 7 / 16, color);
            disc(cx, y + s * 3 / 10, s / 16, color);
            FillArea(cx - stroke / 2 - 1, y + s * 7 / 16, stroke + 2, s * 5 / 16, color);
            break;
        case Icon::Check: {
            int old = stroke;
            stroke = old * 3 / 2;
            line(x + s / 8, cy, x + s * 3 / 8, y + s * 3 / 4, color);
            line(x + s * 3 / 8, y + s * 3 / 4, x + s * 7 / 8, y + s / 4, color);
            stroke = old;
            break;
        }
        case Icon::Plus: {
            int old = stroke;
            stroke = old * 3 / 2;
            line(cx, y + s / 6, cx, y + s * 5 / 6, color);
            line(x + s / 6, cy, x + s * 5 / 6, cy, color);
            stroke = old;
            break;
        }
        case Icon::Up:
            line(cx, y + s / 8, cx, y + s * 7 / 8, color);
            line(cx - s / 4, y + s * 3 / 8, cx, y + s / 8, color);
            line(cx + s / 4, y + s * 3 / 8, cx, y + s / 8, color);
            break;
        case Icon::Folder:
            rect(x + s / 10, y + s / 3, s * 4 / 5, s / 2, color);
            line(x + s / 10, y + s / 4, x + s * 2 / 5, y + s / 4, color);
            line(x + s / 10, y + s / 4, x + s / 10, y + s / 3, color);
            line(x + s * 2 / 5, y + s / 4, x + s / 2, y + s / 3, color);
            break;
        case Icon::Memory:
            rect(x + s / 4, y + s / 4, s / 2, s / 2, color);
            for (int k = 0; k < 3; ++k) {
                int p = x + s / 3 + k * s / 6;
                line(p, y + s / 10, p, y + s / 4, color);
                line(p, y + s * 3 / 4, p, y + s * 9 / 10, color);
                int q = y + s / 3 + k * s / 6;
                line(x + s / 10, q, x + s / 4, q, color);
                line(x + s * 3 / 4, q, x + s * 9 / 10, q, color);
            }
            break;
        case Icon::SdCard: {
            int l = x + s / 4, r = x + s * 3 / 4, t = y + s / 8, b = y + s * 7 / 8, cut = s / 6;
            line(l + cut, t, r, t, color);
            line(r, t, r, b, color);
            line(r, b, l, b, color);
            line(l, b, l, t + cut, color);
            line(l, t + cut, l + cut, t, color);
            for (int k = 0; k < 3; ++k) {
                int p = l + cut + s / 12 + k * s / 9;
                line(p, t + s / 10, p, t + s / 4, color);
            }
            break;
        }
        case Icon::BookFull:
        case Icon::BookEmpty: {
            int bx = x + s / 4, by = y + s / 8, bw = s / 2, bh = s * 3 / 4;
            if (icon == Icon::BookFull) {
                FillArea(bx, by, bw, bh, color);
                FillArea(bx + bw / 4, by + bh / 5, bw / 2, stroke, WHITE);
            } else {
                rect(bx, by, bw, bh, color);
                line(bx + bw / 4, by + bh / 5, bx + bw * 3 / 4, by + bh / 5, color);
            }
            break;
        }
        case Icon::Mail:
            rect(x + s / 10, y + s / 4, s * 4 / 5, s / 2, color);
            line(x + s / 10, y + s / 4, cx, y + s * 9 / 16, color);
            line(x + s * 9 / 10, y + s / 4, cx, y + s * 9 / 16, color);
            break;
        case Icon::Key:
            circle(x + s * 3 / 10, cy, s / 5, color);
            line(x + s / 2, cy, x + s * 9 / 10, cy, color);
            line(x + s * 3 / 4, cy, x + s * 3 / 4, cy + s / 6, color);
            line(x + s * 9 / 10, cy, x + s * 9 / 10, cy + s / 6, color);
            break;
        case Icon::Logout:
            line(x + s / 2, y + s / 8, x + s / 8, y + s / 8, color);
            line(x + s / 8, y + s / 8, x + s / 8, y + s * 7 / 8, color);
            line(x + s / 8, y + s * 7 / 8, x + s / 2, y + s * 7 / 8, color);
            line(x + s * 3 / 8, cy, x + s * 7 / 8, cy, color);
            line(x + s * 5 / 8, y + s / 4, x + s * 7 / 8, cy, color);
            line(x + s * 5 / 8, y + s * 3 / 4, x + s * 7 / 8, cy, color);
            break;
        case Icon::Back:
        case Icon::Next: {
            int old = stroke;
            stroke = old * 3 / 2;
            int tip = icon == Icon::Back ? x + s / 3 : x + s * 2 / 3;
            int tail = icon == Icon::Back ? x + s * 2 / 3 : x + s / 3;
            line(tail, y + s / 6, tip, cy, color);
            line(tip, cy, tail, y + s * 5 / 6, color);
            stroke = old;
            break;
        }
    }
}

}  // namespace kn
