#include <iostream>
#include <graphics.h>
#include <conio.h>
#include <ctime>
#include <vector>
#include <queue>
#include <random>
#include <windows.h>
#include <tchar.h>
using namespace std;



int g_row = 10;
int g_col = 10;
int g_mineNum = 10;
constexpr int CELL_SIZE = 30;

#define ROW g_row
#define COL g_col
#define MINE_NUM g_mineNum

enum CellState { HIDDEN, REVEALED, FLAGGED };

vector<vector<int>> map;           // -1: 雷, 0~8: 周围雷数
vector<vector<CellState>> show;    // 显示状态
bool firstClick = true;      // 首次点击标志
bool gameOver = false;


bool inBoard(int r, int c) {
    return r >= 0 && r < ROW && c >= 0 && c < COL;
}
// ================== 菜单界面 ==================
bool ShowMenu() {
    const int menuW = 400, menuH = 300;
    const int btnW = 200, btnH = 50;
    const int btnX = (menuW - btnW) / 2;
    const int btnY1 = 150, btnY2 = 220;

    // 难度按钮配置
    const int diffBtnW = 110, diffBtnH = 40;
    const int diffBtnY = 80;
    const int diffX1 = 20;
    const int diffX2 = diffX1 + diffBtnW + 15;
    const int diffX3 = diffX2 + diffBtnW + 15;
    int curDiff = 1; // 0=简单 1=普通 2=困难，默认选中普通

    initgraph(menuW, menuH);
    BeginBatchDraw();
    SetWindowText(GetHWnd(), _T("扫雷 - 菜单"));

    while (true) {
        // 绘制背景与标题
        setbkcolor(WHITE);
        cleardevice();
        settextcolor(BLACK);
        setbkmode(TRANSPARENT);
        settextstyle(36, 0, _T("宋体"));
        outtextxy(160, 30, _T("扫雷"));

        // 绘制难度按钮
        setlinecolor(BLACK);
        settextstyle(20, 0, _T("宋体"));

        // 简单按钮
        if (curDiff == 0) { setfillcolor(DARKGRAY); settextcolor(WHITE); }
        else { setfillcolor(LIGHTGRAY); settextcolor(BLACK); }
        fillrectangle(diffX1, diffBtnY, diffX1 + diffBtnW, diffBtnY + diffBtnH);
        rectangle(diffX1, diffBtnY, diffX1 + diffBtnW, diffBtnY + diffBtnH);
        outtextxy(diffX1 + 35, diffBtnY + 10, _T("简单"));

        // 普通按钮
        if (curDiff == 1) { setfillcolor(DARKGRAY); settextcolor(WHITE); }
        else { setfillcolor(LIGHTGRAY); settextcolor(BLACK); }
        fillrectangle(diffX2, diffBtnY, diffX2 + diffBtnW, diffBtnY + diffBtnH);
        rectangle(diffX2, diffBtnY, diffX2 + diffBtnW, diffBtnY + diffBtnH);
        outtextxy(diffX2 + 35, diffBtnY + 10, _T("普通"));

        // 困难按钮
        if (curDiff == 2) { setfillcolor(DARKGRAY); settextcolor(WHITE); }
        else { setfillcolor(LIGHTGRAY); settextcolor(BLACK); }
        fillrectangle(diffX3, diffBtnY, diffX3 + diffBtnW, diffBtnY + diffBtnH);
        rectangle(diffX3, diffBtnY, diffX3 + diffBtnW, diffBtnY + diffBtnH);
        outtextxy(diffX3 + 35, diffBtnY + 10, _T("困难"));

        // 绘制功能按钮
        setfillcolor(LIGHTGRAY);
        settextcolor(BLACK);
        settextstyle(24, 0, _T("宋体"));
        // 开始游戏
        fillrectangle(btnX, btnY1, btnX + btnW, btnY1 + btnH);
        rectangle(btnX, btnY1, btnX + btnW, btnY1 + btnH);
        outtextxy(btnX + 50, btnY1 + 10, _T("开始游戏"));
        // 关闭游戏
        fillrectangle(btnX, btnY2, btnX + btnW, btnY2 + btnH);
        rectangle(btnX, btnY2, btnX + btnW, btnY2 + btnH);
        outtextxy(btnX + 50, btnY2 + 10, _T("关闭游戏"));

        FlushBatchDraw();

        // 鼠标事件处理
        ExMessage msg;
        while (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_LBUTTONDOWN) {
                int mx = msg.x, my = msg.y;

                // 难度按钮点击切换
                if (my >= diffBtnY && my <= diffBtnY + diffBtnH) {
                    if (mx >= diffX1 && mx <= diffX1 + diffBtnW) curDiff = 0;
                    else if (mx >= diffX2 && mx <= diffX2 + diffBtnW) curDiff = 1;
                    else if (mx >= diffX3 && mx <= diffX3 + diffBtnW) curDiff = 2;
                }

                // 开始游戏
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY1 && my <= btnY1 + btnH) {
                    if (curDiff == 0) {
						cout << "0";
                        g_row = 10;
						g_col = 10;
						g_mineNum = 10;
                    }
					else if (curDiff == 1) {
						cout << "1" << endl;
                        g_row = 16;
                        g_col = 16;
						g_mineNum = 40;
						//cout << "g_row: " << g_row << ", g_col: " << g_col << ", g_mineNum: " << g_mineNum << endl;
					}
					else if (curDiff == 2) {
						cout << "2" << endl;
                        g_row = 30;
                        g_col = 30;
                        g_mineNum = 99;
					}
                    EndBatchDraw();
                    closegraph();
                    return true;
                }
                // 关闭游戏
                if (mx >= btnX && mx <= btnX + btnW && my >= btnY2 && my <= btnY2 + btnH) {
                    EndBatchDraw();
                    closegraph();
                    return false;
                }
            }
        }
        Sleep(10);
    }
}

void PlaceMines(int avoidR, int avoidC) {
    // 避免首点和周围布雷
    std::vector<std::pair<int, int>> positions;
    for (int i = 0; i < ROW; ++i)
        for (int j = 0; j < COL; ++j) {
            if (abs(i - avoidR) <= 1 && abs(j - avoidC) <= 1) continue;
            positions.push_back(std::make_pair(i, j));
        }
    std::shuffle(positions.begin(), positions.end(), std::mt19937((unsigned)time(nullptr)));
    for (int i = 0; i < MINE_NUM; ++i) {
        int r = positions[i].first, c = positions[i].second;
        map[r][c] = -1;
    }
    // 计算数字
    for (int i = 0; i < ROW; ++i)
        for (int j = 0; j < COL; ++j) {
            if (map[i][j] == -1) continue;
            int cnt = 0;
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc)
                    if (inBoard(i + dr, j + dc) && map[i + dr][j + dc] == -1)
                        ++cnt;
            map[i][j] = cnt;
        }
}

void InitGame() {
    map.assign(ROW, vector<int>(COL, 0));
    show.assign(ROW, vector<CellState>(COL, HIDDEN));
    firstClick = true;
    gameOver = false;
}

// ================== 绘制 ==================

void DrawMap() {
    cleardevice();


    for (int i = 0; i < ROW; ++i) {
        for (int j = 0; j < COL; ++j) {
            int x = j * CELL_SIZE, y = i * CELL_SIZE ;
            // 背景
            if (show[i][j] == HIDDEN) {
                setfillcolor(LIGHTGRAY);
                fillrectangle(x, y, x + CELL_SIZE, y + CELL_SIZE);
                setfillcolor(DARKGRAY);
                solidrectangle(x, y+(CELL_SIZE / 10)*9, x + CELL_SIZE, y + CELL_SIZE);
                solidrectangle(x + (CELL_SIZE / 10) * 9, y, x + CELL_SIZE, y + CELL_SIZE);
                setfillcolor(WHITE);
                solidrectangle(x, y, x + CELL_SIZE, y + (CELL_SIZE / 10));
                solidrectangle(x, y, x + (CELL_SIZE / 10), y + CELL_SIZE);
                setfillcolor(DARKGRAY);
                setlinecolor(DARKGRAY);
				POINT pts_up[3] = {
					{x + CELL_SIZE, y },
					{x + CELL_SIZE , y + (CELL_SIZE / 10)},
					{x + (CELL_SIZE / 10) * 9, y + (CELL_SIZE / 10)}
				};
                fillpolygon(pts_up, 3);
                POINT pts_down[3] = {
                    {x , y + CELL_SIZE},
                    {x + (CELL_SIZE / 10) , y + CELL_SIZE},
                    {x + (CELL_SIZE / 10), y + (CELL_SIZE / 10) * 9}
                };
				fillpolygon(pts_down, 3);
            }
            else {
                setfillcolor(WHITE);
                fillrectangle(x, y, x + CELL_SIZE, y + CELL_SIZE);
            }
            setlinecolor(BLACK);
            rectangle(x, y, x + CELL_SIZE, y + CELL_SIZE);

            // 旗子
            if (show[i][j] == FLAGGED) {
                setfillcolor(LIGHTGRAY);
                fillrectangle(x, y, x + CELL_SIZE, y + CELL_SIZE);
                setfillcolor(RED);
                POINT pts[3] = {
                    {x + CELL_SIZE / 2, y + CELL_SIZE / 4},
                    {x + CELL_SIZE / 2 + 8, y + CELL_SIZE / 2},
                    {x + CELL_SIZE / 2, y + CELL_SIZE * 3 / 4}
                };
                fillpolygon(pts, 3);

            }
            // 数字或雷
            if (show[i][j] == REVEALED) {
                if (map[i][j] == -1) {
                    setfillcolor(RED);
                    fillcircle(x + CELL_SIZE / 2, y + CELL_SIZE / 2, CELL_SIZE / 3);
                }
                else if (map[i][j] > 0) {
                    COLORREF color = BLACK;
                    switch (map[i][j]) {
                    case 1: color = BLUE; break;
                    case 2: color = GREEN; break;
                    case 3: color = RED; break;
                    case 4: color = BROWN; break;
                    default: color = BLACK; break;
                    }
                    settextcolor(color);
                    settextstyle(20, 0, _T("宋体"));
                    setbkmode(TRANSPARENT);
                    TCHAR str[2];
                    _stprintf_s(str, _T("%d"), map[i][j]);
                    outtextxy(x + (CELL_SIZE - textwidth(str)) / 2,
                        y + (CELL_SIZE - textheight(str)) / 2, str);
                }
            }
        }
    }
}

// ================== 展开格子（BFS） ==================
void Reveal(int r, int c) {
    if (!inBoard(r, c) || show[r][c] != HIDDEN) return;
    std::queue<std::pair<int, int>> q;
    q.push(std::make_pair(r, c));
    while (!q.empty()) {
        std::pair<int, int> p = q.front(); q.pop();
        int x = p.first, y = p.second;
        if (!inBoard(x, y) || show[x][y] != HIDDEN) continue;
        show[x][y] = REVEALED;
        if (map[x][y] == 0) {
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc)
                    if (dr != 0 || dc != 0)
                        q.push(std::make_pair(x + dr, y + dc));
        }
    }
}

// ================== 检查胜利 ==================
bool CheckWin() {
    for (int i = 0; i < ROW; ++i)
        for (int j = 0; j < COL; ++j)
            if (map[i][j] != -1 && show[i][j] != REVEALED)
                return false;
    return true;
}

// ================== 主循环 ==================
int main() {
	if (!ShowMenu()) return 0; // 显示菜单，返回false则退出
    initgraph(COL * CELL_SIZE, ROW * CELL_SIZE);
    // 用 Windows API 设置窗口标题
    SetWindowText(GetHWnd(), _T("扫雷"));
    InitGame();
    DrawMap();

    ExMessage msg;
    while (true) {
        if (peekmessage(&msg, EM_MOUSE | EM_KEY)) {
            // 游戏结束后，任意键重开
            if (gameOver) {
                if (msg.message == WM_KEYDOWN || msg.message == WM_LBUTTONDOWN || msg.message == WM_RBUTTONDOWN) {
                    if (!ShowMenu()) return 0; // 显示菜单，返回false则退出
                    initgraph(COL * CELL_SIZE, ROW * CELL_SIZE );
                    // 用 Windows API 设置窗口标题
                    SetWindowText(GetHWnd(), _T("扫雷"));
                    InitGame();
                    DrawMap();
                }
                continue;
            }
            // 鼠标左键：翻开
            if (msg.message == WM_LBUTTONDOWN) {
                int c = msg.x / CELL_SIZE, r = msg.y / CELL_SIZE;
                if (!inBoard(r, c) || show[r][c] == FLAGGED) continue;
                // 首次点击，布雷，保证首点安全
                if (firstClick) {
                    PlaceMines(r, c);
                    firstClick = false;

                }
                if (map[r][c] == -1) {
                    // 踩雷，全部翻开

                    for (int i = 0; i < ROW; ++i)
                        for (int j = 0; j < COL; ++j)
                            if (map[i][j] == -1)
                                show[i][j] = REVEALED;
                    DrawMap();
                    MessageBox(GetHWnd(), _T("踩到雷了！按任意键回到主菜单"), _T("游戏失败"), MB_OK);
                    gameOver = true;
                }
                else {
                    Reveal(r, c);
                    DrawMap();
                    if (CheckWin()) {

                        MessageBox(GetHWnd(), _T("排雷成功！按任意键回到主菜单开"), _T("胜利"), MB_OK);
                        gameOver = true;
                    }
                }
            }
            // 鼠标右键：插旗/取消旗
            else if (msg.message == WM_RBUTTONDOWN) {
                int c = msg.x / CELL_SIZE, r = msg.y / CELL_SIZE;
                if (!inBoard(r, c) || show[r][c] == REVEALED) continue;
                if (show[r][c] == HIDDEN)
                    show[r][c] = FLAGGED;
                else if (show[r][c] == FLAGGED)
                    show[r][c] = HIDDEN;
                DrawMap();
            }
        }
        Sleep(10);
    }
    closegraph();
    return 0;
}
