#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <unordered_set>
using namespace std;

const int N = 8;

enum class Player { BLACK, WHITE, NONE };
class Position 
{
public:
    int x, y;
    Position(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Position& other) const 
    {
        return x == other.x && y == other.y;
    }
};

class Move 
{
public:
    Position from, to, obstacle;
    Move(Position f, Position t, Position o) : from(f), to(t), obstacle(o) {}
};

class Board {
private:
   
    
    vector<Position> blackAmazons;
    vector<Position> whiteAmazons;
    Player currentPlayer;

public:
    vector<vector<bool>> obstacles;
    vector<vector<Player>> grid;
    Board() 
    {
        grid.resize(N, vector<Player>(N, Player::NONE));
        obstacles.resize(N, vector<bool>(N, false));
        currentPlayer = Player::BLACK;

        // 初始化黑方亚马逊位置
        blackAmazons = { Position(0,2), Position(2,0), Position(5,0), Position(7,2) };
        for (auto& pos : blackAmazons) 
        {
            grid[pos.y][pos.x] = Player::BLACK;
        }

        // 初始化白方亚马逊位置
        whiteAmazons = { Position(0,5), Position(2,7), Position(5,7), Position(7,5) };
        for (auto& pos : whiteAmazons)
        {
            grid[pos.y][pos.x] = Player::WHITE;
        }
    }

    void display() //打印棋盘
    {
        system("cls");
        system("color F0");
        system("mode con cols=80 lines=300");
        cout << "输入-1可暂停游戏并打开菜单" << endl;
        cout << "先输入横轴坐标再输入纵轴坐标" << endl;
        cout << endl << endl;
        cout << "当前玩家: " << (currentPlayer == Player::BLACK ? "黑方(B)" : "白方(W)") << endl;
        cout << endl;
        cout << "  ";
        for (int i = 0; i < N; i++)
        {
            cout << i << " ";
        }
        cout << endl;
        
        for (int y = 0; y < N; y++) 
        {
            cout << y << " ";
            for (int x = 0; x < N; x++) 
            {
                if (obstacles[y][x]) 
                {
                    cout << "↓ ";
                }
                else 
                {
                    
                    switch (grid[y][x]) 
                    {
                    case Player::BLACK: cout << "● "; break;
                    case Player::WHITE: cout << "○ "; break;
                    case Player::NONE: cout << "  "; break;
                    }
                }
            }
            cout << endl;
        }
        cout << endl;
    }

    bool isValidPosition(const Position& pos)//不超过棋盘边界
    {
        return pos.x >= 0 && pos.x < N && pos.y >= 0 && pos.y < N;
    }

    bool isEmpty(const Position& pos) //空白位置
    {
        return grid[pos.y][pos.x] == Player::NONE && !obstacles[pos.y][pos.x];
    }

    bool isQueenMoveValid(const Position& from, const Position& to) //移动是否合法
    {
        if (!isValidPosition(from) || !isValidPosition(to)) return false;//越界
        if (!isEmpty(to)) return false;//已落子
        if (from == to) return false;//原地不动

        int dx = to.x - from.x;
        int dy = to.y - from.y;

        // 检查是否是对角线、水平或垂直移动
        if (abs(dx) != abs(dy) && dx != 0 && dy != 0) return false;

        // 检查路径上是否有障碍
        int stepX = (dx == 0) ? 0 : dx / abs(dx);//方向向量
        int stepY = (dy == 0) ? 0 : dy / abs(dy);

        int x = from.x + stepX;
        int y = from.y + stepY;

        while (x != to.x || y != to.y)
        {
            if (!isEmpty(Position(x, y))) return false;
            x += stepX;
            y += stepY;
        }

        return true;
    }

    vector<Position> getPossibleMoves(const Position& amazon) //AI获取所有棋子可能移动
    {
        vector<Position> moves;
        for (int dx = -1; dx <= 1; dx++) 
        {
            for (int dy = -1; dy <= 1; dy++) 
            {
                if (dx == 0 && dy == 0) continue;

                for (int step = 1; step < N; step++)//最大步长为8
                {
                    Position target(amazon.x + dx * step, amazon.y + dy * step);
                    if (isQueenMoveValid(amazon, target)) 
                    {
                        moves.push_back(target);
                    }
                    else 
                    {
                        break;
                    }
                }
            }
        }
        return moves;
    }
    void doMoveQueen(Position from, Position to)
    {
        Player player = grid[from.y][from.x];
        grid[from.y][from.x] = Player::NONE;
        grid[to.y][to.x] = player;
    
    }
    vector<Position> getPossibleObstacles(const Position& from, const Position& to) //AI获取所有可放剑的位置
    {
        doMoveQueen(from, to);
        vector<Position> obstaclesPos;
        for (int dx = -1; dx <= 1; dx++) 
        {
            for (int dy = -1; dy <= 1; dy++) 
            {
                if (dx == 0 && dy == 0) continue;

                for (int step = 1; step < N; step++) 
                {
                    Position target(to.x + dx * step, to.y + dy * step);
                    
                    if (isValidPosition(target) && isEmpty(target)) 
                    {
                        obstaclesPos.push_back(target);
                    }
                    else 
                    {
                        break;
                    }
                }
            }
        }
        doMoveQueen(to, from);
        return obstaclesPos;
    }

    bool makeMove(const Move& move)//移动棋子，放下障碍，更新状态，切换玩家
    {
       // if (!isQueenMoveValid(move.from, move.to)) return false;//棋子是否合法
        //if (!isValidPosition(move.obstacle) || !isEmpty(move.obstacle)) return false;//剑是否合法
       // 移动棋子
        Player player = grid[move.from.y][move.from.x];
        doMoveQueen(move.from, move.to);
        // 检查释放障碍物放置是否合法（皇后走法）
        if (!isQueenMoveValid(move.to, move.obstacle))
        {
            //撤销移动棋子
            doMoveQueen(move.to, move.from);
    
            return false;
        }

         // 更新棋的位置列表
        auto& amazons = (player == Player::BLACK) ? blackAmazons : whiteAmazons;//获取当前棋所对应列表
        for (auto& pos : amazons) 
        {
            if (pos == move.from) 
            {
                pos = move.to;
                break;
            }
        }
        

        // 放置障碍
        obstacles[move.obstacle.y][move.obstacle.x] = true;

        // 切换玩家
        currentPlayer = (currentPlayer == Player::BLACK) ? Player::WHITE : Player::BLACK;

        return true;
    }

    bool hasValidMoves(Player player) //当前玩家是否还有自由度
    {
        const auto& amazons = (player == Player::BLACK) ? blackAmazons : whiteAmazons;

        for (const auto& amazon : amazons) 
        {
            vector<Position> moves = getPossibleMoves(amazon);
            if (!moves.empty()) 
            {
                return true;
                //return mobes.size();
            }
        }
        return false;
    }
    bool unmakeMove(const Move& move)//移动棋子，放下障碍，更新状态，切换玩家
    {
        
        // 移动棋子
        Player player = grid[move.to.y][move.to.x];
        doMoveQueen(move.to, move.from);
        auto& amazons = (player == Player::BLACK) ? blackAmazons : whiteAmazons;//获取当前棋所对应列表
        for (auto& pos : amazons)
        {
            if (pos == move.to)
            {
                pos = move.from;
                break;
            }
        }


        // 放置障碍
        obstacles[move.obstacle.y][move.obstacle.x] = false;

        // 切换玩家
        currentPlayer = (currentPlayer == Player::BLACK) ? Player::WHITE : Player::BLACK;

        return true;
    }

   
    bool isGameOver() 
    {
        return !hasValidMoves(currentPlayer);
    }
    //这些都在private里
    Player getCurrentPlayer() { return currentPlayer; }
    vector<Position> getBlackAmazons() { return blackAmazons; }
    vector<Position> getWhiteAmazons() { return whiteAmazons; }

    void saveToFile(const string& filename) 
    {
        ofstream file(filename);
        if (!file) 
        {
            cout << "无法保存文件!" << endl;
            return;
        }

        // 保存当前玩家
        file << (currentPlayer == Player::BLACK ? 0 : 1) << endl;

        // 保存障碍物
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++) 
            {
                file << (obstacles[y][x] ? 1 : 0) << " ";
            }
            file << endl;
        }

        // 保存棋盘状态
        for (int y = 0; y < N; y++) 
        {
            for (int x = 0; x < N; x++) 
            {
                if (grid[y][x] == Player::BLACK) file << "B ";
                else if (grid[y][x] == Player::WHITE) file << "W ";
                else file << ". ";
            }
            file << endl;
        }

        file.close();
        cout << "游戏已保存到 " << filename << endl;
    }

    bool loadFromFile(const string& filename) 
    {
        ifstream file(filename);
        if (!file) 
        {
            cout << "无法读取文件!" << endl;
            return false;
        }

        // 重置棋盘
        grid = vector<vector<Player>>(N, vector<Player>(N, Player::NONE));
        obstacles = vector<vector<bool>>(N, vector<bool>(N, false));
        blackAmazons.clear();
        whiteAmazons.clear();

        // 读取当前玩家
        int player;
        file >> player;
        currentPlayer = (player == 0) ? Player::BLACK : Player::WHITE;

        // 读取障碍物
        for (int y = 0; y < N; y++) 
        {
            for (int x = 0; x < N; x++)
            {
                int obstacle;
                file >> obstacle;
                obstacles[y][x] = (obstacle == 1);
            }
        }

        // 读取棋盘状态
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++)
            {
                char cell;
                file >> cell;
                if (cell == 'B') 
                {
                    grid[y][x] = Player::BLACK;
                    blackAmazons.push_back(Position(x, y));
                }
                else if (cell == 'W')
                {
                    grid[y][x] = Player::WHITE;
                    whiteAmazons.push_back(Position(x, y));
                }
                else 
                {
                    grid[y][x] = Player::NONE;
                }
            }
        }

        file.close();
        cout << "游戏已从 " << filename << " 加载" << endl;
        return true;
    }
};

class AI_ProMax1
{
private:
    Player aiPlayer;
    Board board;//相当于获取局部全局变量
public:
    AI_ProMax1(Board b, Player a) : board(b), aiPlayer(a) {}//构造函数

    double evaluate() {
        if (board.isGameOver())
        {
            return aiPlayer == Player::WHITE ? -1000 : 1000;
        }

     
        double whiteControl = calculateControl(true);
        double blackControl = calculateControl(false);

        // 添加棋子位置价值
        double whitePosition = calculatePositionScore(true);
        double blackPosition = calculatePositionScore(false);

        double score =
            (whiteControl - blackControl) * 1.5 + (whitePosition - blackPosition) * 1.0;

        return  -score;
    }
    double calculateControl(bool forWhite)
    {
        double control = 0;
        Player amazonType = forWhite ? Player::WHITE : Player::BLACK;
        vector<Move> allliberty = getAllPossibleMoves(amazonType);
        return allliberty.size();
    }


    double calculatePositionScore(bool forWhite)
    {
        double score = 0;
        Player amazonType = forWhite ? Player::WHITE : Player::BLACK;

        // 中心位置更有价值
        vector<vector<int>> positionWeights = {
            {-100, 2, 3, 3, 3, 3, 2, -100},
            {2, 3, 4, 4, 4, 4, 3, 2},
            {3, 4, 10, 10, 10, 10, 4, 3},
            {3, 4, 10, 10, 10, 10, 4, 3},
            {3, 4, 10, 10, 10, 10, 4, 3},
            {3, 4, 10, 10, 10, 10, 10, 3},
            {2, 3, 4, 4, 4, 4, 3, 2},
            {-100, 2, 3, 3, 3, 3, 2, -100}
        };

        vector<Position> amazons = (amazonType == Player::BLACK) ?
            board.getBlackAmazons() : board.getWhiteAmazons();
        for (auto& count : amazons)
        {
            score += positionWeights[count.y][count.x];
        }
        return score;
    }
    vector<Move> getAllPossibleMoves(Player aiplayer)
    {
        vector<Move> moves;
        vector<Position> amazons = (aiplayer == Player::BLACK) ?
            board.getBlackAmazons() : board.getWhiteAmazons();

        for (const auto& amazon : amazons)
        {
            vector<Position> amazonMoves = board.getPossibleMoves(amazon);
            for (const auto& target : amazonMoves)
            {
                vector<Position> obstaclePositions = board.getPossibleObstacles(amazon, target);//from//to
                for (const auto& obstacle : obstaclePositions)
                {
                    moves.push_back(Move(amazon, target, obstacle));
                }
            }
        }

        return moves;
    }
    pair<double, Move> minimax(int depth, double alpha, double beta, Player aiplayer)//本质是回溯dfs算法
    {
        if (depth == 0 || board.isGameOver())
        {
            return { evaluate(),Move(Position(-1, -1), Position(-1, -1), Position(-1, -1)) }; //evaluate()
        }

        vector<Move> moves = getAllPossibleMoves(aiplayer);
        if (moves.empty())
        {
            return { evaluate(), Move(Position(-1, -1), Position(-1, -1), Position(-1, -1)) };
        }

        // 在minimax函数开头添加：
        sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
            // 简单的启发式：射箭位置靠近中心的走法更好
            return (abs(a.obstacle.x - N / 2) + abs(a.obstacle.y - N / 2)) <
                (abs(b.obstacle.x - N / 2) + abs(b.obstacle.y - N / 2));
            });


        Move bestMove = moves[0];
        double bestValue;
        if (aiplayer == Player::WHITE)
        {
            bestValue = -numeric_limits<double>::infinity();
            for (const Move& move : moves)//横向遍历
            {
                board.makeMove(move);
                double value = minimax(depth - 1, alpha, beta, Player::BLACK).first;
                board.unmakeMove(move);
                if (value > bestValue)
                {
                    bestValue = value;
                    bestMove = move;
                }
                alpha = max(alpha, bestValue);
                if (beta <= alpha)
                {
                    break; // β剪枝
                }
            }
        }
        else
        {
            bestValue = numeric_limits<double>::infinity();
            for (const Move& move : moves) {
                board.makeMove(move);
                double value = minimax(depth - 1, alpha, beta, Player::WHITE).first;
                board.unmakeMove(move);

                if (value < bestValue) {
                    bestValue = value;
                    bestMove = move;
                }

                beta = min(beta, bestValue);
                if (beta <= alpha) {
                    break; // α剪枝
                }
            }

        }
        return { bestValue, bestMove };

    }
    Move findBestMove(int maxDepth, int timeLimitMs)
    {
        auto startTime = chrono::steady_clock::now();
        Move bestMove({ -1, -1 }, { -1, -1 }, { -1, -1 });

        // 迭代加深
        for (int depth = 1; depth <= maxDepth; depth++)
        {

            cout << "当前搜索深度为" << depth << endl;
            auto currentTime = chrono::steady_clock::now();
            auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentTime - startTime);

            if (elapsed.count() > timeLimitMs * 0.1)
            {
                break;
            }

            auto result = minimax(depth, -numeric_limits<double>::infinity(),
                numeric_limits<double>::infinity(), aiPlayer);

            if (result.first < 2000)
            { // 避免选择导致立即失败的走法
                bestMove = result.second;
            }

            // cout << "Depth " << depth << " completed. Best score: " << result.first << endl;

             // 如果找到必胜走法，提前返回
            if (result.first <-900)
            {
                break;
            }




        }

        return bestMove;
    }





};
class AI_ProMax
{
private:
    Player aiPlayer;
    Board board;//相当于获取局部全局变量
public:
    AI_ProMax(Board b,Player a) : board(b), aiPlayer(a){}//构造函数

    double evaluate() {
        if (board.isGameOver())
        {
            return aiPlayer == Player::WHITE ? -1000 : 1000;
        }

        // 使用更轻量的评估指标
     //   double whiteMobility = calculateMobility(true);
      //  double blackMobility = calculateMobility(false);

        // 替换昂贵的territory计算
        double whiteControl = calculateControl(true);
        double blackControl = calculateControl(false);

        // 添加棋子位置价值
        double whitePosition = calculatePositionScore(true);
        double blackPosition = calculatePositionScore(false);

        double score =  
            (whiteControl - blackControl) * 1.5 +(whitePosition - blackPosition) * 1.0;

        return  -score;
    }
    double calculateControl(bool forWhite) 
    {
        double control = 0;
        Player amazonType = forWhite ? Player::WHITE : Player::BLACK;
        vector<Move> allliberty = getAllPossibleMoves(amazonType);
        return allliberty.size();
    }

   
    double calculatePositionScore(bool forWhite) 
    {
        double score = 0;
        Player amazonType = forWhite ? Player::WHITE : Player::BLACK;

        // 中心位置更有价值
        vector<vector<int>> positionWeights = {
            {1, 2, 3, 3, 3, 3, 2, 1},
            {2, 3, 4, 4, 4, 4, 3, 2},
            {3, 4, 5, 5, 5, 5, 4, 3},
            {3, 4, 5, 6, 6, 5, 4, 3},
            {3, 4, 5, 6, 6, 5, 4, 3},
            {3, 4, 5, 5, 5, 5, 4, 3},
            {2, 3, 4, 4, 4, 4, 3, 2},
            {1, 2, 3, 3, 3, 3, 2, 1}
        };

        vector<Position> amazons = (amazonType == Player::BLACK) ?
            board.getBlackAmazons() : board.getWhiteAmazons();
        for (auto& count : amazons)
        {
            score += positionWeights[count.y][count.x];
        }
        return score;
    }
    vector<Move> getAllPossibleMoves(Player aiplayer)
    {
        vector<Move> moves;
        vector<Position> amazons = (aiplayer == Player::BLACK) ?
            board.getBlackAmazons() : board.getWhiteAmazons();

        for (const auto& amazon : amazons)
        {
            vector<Position> amazonMoves = board.getPossibleMoves(amazon);
            for (const auto& target : amazonMoves)
            {
                vector<Position> obstaclePositions = board.getPossibleObstacles(amazon, target);//from//to
                for (const auto& obstacle : obstaclePositions)
                {
                    moves.push_back(Move(amazon, target, obstacle));
                }
            }
        }

        return moves;
    }
    pair<double, Move> minimax(int depth, double alpha, double beta, Player aiplayer)//本质是回溯dfs算法
    {
        if (depth == 0 || board.isGameOver())
        {
            return { evaluate(),Move(Position(-1, -1), Position(-1, -1), Position(-1, -1)) }; //evaluate()
        }

        vector<Move> moves = getAllPossibleMoves(aiplayer);
        if (moves.empty())
        {
            return { evaluate(), Move(Position(-1, -1), Position(-1, -1), Position(-1, -1)) };
        }

        // 在minimax函数开头添加：
        sort(moves.begin(), moves.end(), [&](const Move& a, const Move& b) {
            // 简单的启发式：射箭位置靠近中心的走法更好
            return (abs(a.obstacle.x - N / 2) + abs(a.obstacle.y - N / 2)) <
                (abs(b.obstacle.x - N / 2) + abs(b.obstacle.y - N / 2));
            });
            

        Move bestMove = moves[0];
        double bestValue;
        if (aiplayer == Player::BLACK)
        {
            bestValue = -numeric_limits<double>::infinity();
            for (const Move& move : moves)//横向遍历
            {
                board.makeMove(move);
                double value = minimax(depth - 1, alpha, beta, Player::WHITE).first;
                board.unmakeMove(move);
                if (value > bestValue)
                {
                    bestValue = value;
                    bestMove = move;
                }
                alpha = max(alpha, bestValue);
                if (beta <= alpha)
                {
                    break; // β剪枝
                }
            }
        }
        else
        {
            bestValue = numeric_limits<double>::infinity();
            for (const Move& move : moves) {
                board.makeMove(move);
                double value = minimax(depth - 1, alpha, beta, Player::BLACK).first;
                board.unmakeMove(move);

                if (value < bestValue) {
                    bestValue = value;
                    bestMove = move;
                }

                beta = min(beta, bestValue);
                if (beta <= alpha) {
                    break; // α剪枝
                }
            }

        }
        return { bestValue, bestMove };

    }
    Move findBestMove(int maxDepth, int timeLimitMs)
    {
        auto startTime = chrono::steady_clock::now();
        Move bestMove({ -1, -1 }, { -1, -1 }, { -1, -1 });

        // 迭代加深
        for (int depth = 1; depth <= maxDepth; depth++)
        {

            cout << "当前搜索深度为" << depth << endl;
            auto currentTime = chrono::steady_clock::now();
            auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentTime - startTime);

            if (elapsed.count() > timeLimitMs * 0.1)
            {
                break;
            }

            auto result = minimax(depth, -numeric_limits<double>::infinity(),
                numeric_limits<double>::infinity(), aiPlayer);

            if (result.first > -2000)
            { // 避免选择导致立即失败的走法
                bestMove = result.second;
            }

            // cout << "Depth " << depth << " completed. Best score: " << result.first << endl;

             // 如果找到必胜走法，提前返回
            if (result.first > 900) 
            {
                break;
            }

           


        }

        return bestMove;
    }





};











class AI 
{
private:
    Player aiPlayer;

public:
    AI(Player player) : aiPlayer(player) {}

    Move getBestMove(Board& board) 
    {
        vector<Move> allMoves = getAllPossibleMoves(board);

        if (allMoves.empty()) 
        {
            // 如果没有合法移动，返回一个无效移动
            return Move(Position(-1, -1), Position(-1, -1), Position(-1, -1));
        }

        // 简单的AI：随机选择一个移动
        srand(time(0));
        return allMoves[rand() % allMoves.size()];
    }

    //类的接口：创建的private，构造函数就要给的值，以及函数调用要给的值
    vector<Move> getAllPossibleMoves(Board& board) 
    {
        vector<Move> moves;
        vector<Position> amazons = (aiPlayer == Player::BLACK) ?
            board.getBlackAmazons() : board.getWhiteAmazons();

        for (const auto& amazon : amazons) 
        {
            vector<Position> amazonMoves = board.getPossibleMoves(amazon);
            for (const auto& target : amazonMoves) 
            {
                vector<Position> obstaclePositions = board.getPossibleObstacles(amazon, target);//from//to
                for (const auto& obstacle : obstaclePositions) 
                {
                    moves.push_back(Move(amazon, target, obstacle));
                }
            }
        }

        return moves;
    }
};


using StatePair = std::pair<std::vector<std::vector<Player>>,
    std::vector<std::vector<bool>>>;

// **手动定义操作符 ==**
bool operator==(const StatePair& lhs, const StatePair& rhs) 
{
    // 依靠 std::pair 内部的 operator== 进行比较
    // std::pair 的比较是先比较 first，再比较 second
    return (lhs.first == rhs.first) && (lhs.second == rhs.second);
}
//unordered_set<vector<vector<Player>>> iMemory;
class Game {
private:
    Board board;
    AI ai;
    int difficultyChoice=1;
  //  AI_ProMax aipromax;
    bool gameRunning;    
    bool isinMenu;
    std::vector<StatePair> Memory;
public:
    Game() : board(), ai(Player::WHITE), gameRunning(false),isinMenu(true) {}

    void showMenu() 
    {
        cout << "=== 亚马逊棋游戏 ===" << endl;
        cout << "1. 新游戏" << endl;
        cout << "2. 保存游戏" << endl;
        cout << "3. 加载游戏" << endl;
        cout << "4. 退出游戏" << endl;
        cout << "5. 继续游戏" << endl;
        cout << "====================" << endl;
    }

        void startNewGame() 
        {
            board = Board(); // 创建一个匿名的临时Board对象
            gameRunning = true;
            playGame();
        }

    void playGame() 
    {
        Memory.push_back({ board.grid, board.obstacles });
        while (gameRunning && !board.isGameOver()&&!isinMenu)
        {

            board.display();

            if (board.getCurrentPlayer() == Player::BLACK)
            {
                if (difficultyChoice == 4)
                {
                    aipromaxTurn();
                }
                else  humanTurn();
               
               
            }
            else 
            {
                if (difficultyChoice==2)
                {
                  aiTurn();
                    
                   
                }
                else if(difficultyChoice==3)
                {
                    
                    aipromaxTurn();
                }
                else  aipromax1Turn();
                
            }

            if (board.isGameOver())
            {
                system("cls");
                board.display();
                Player winner = (board.getCurrentPlayer() == Player::BLACK) ? Player::WHITE : Player::BLACK;

                cout << "游戏结束! 获胜方: " << (winner == Player::BLACK ? "黑方" : "白方") << endl;
                system("timeout /T 3");
                reviewGame();
                gameRunning = false;

            }
            if (find(Memory.begin(), Memory.end(), StatePair{ board.grid, board.obstacles }) == Memory.end())
            {
                Memory.push_back({ board.grid, board.obstacles });
            }
            
  

            

        }
    }
 
    void reviewGame()
    {
        for (auto& memory : Memory)
        {
            cout << "正在复盘" << endl;
           board.grid = memory.first;
           board.obstacles = memory.second;
            board.display();
            system("timeout /T 1");
        }
        system("cls");
    }
    void gotoMenu()
    {
            system("cls");
            isinMenu = true;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');//忽略当前行剩余的所有字符，直到换行符
            run();
         
      
    }
    void humanTurn() 
    {
        //cout << "你的回合 (黑方)" << endl;

        // 获取所有可能的黑棋位置
        vector<Position> amazons = board.getBlackAmazons();
        vector<Move> possibleMoves;
      
        for ( auto& amazon : amazons) 
        {//获取所有移动
            vector<Position> moves = board.getPossibleMoves(amazon);
            for ( auto& target : moves) 
            {//获取所有可释放障碍
                vector<Position> obstacles = board.getPossibleObstacles(amazon, target);
                for ( auto& obstacle : obstacles) 
                {//存储棋，移动，障碍的组合
                    possibleMoves.push_back(Move(amazon, target, obstacle));
                }
            }
        }

        if (possibleMoves.empty()) {
            cout << "没有合法移动! 你输了!" << endl;
            gameRunning = false;
            return;
        }

        // 显示可移动的亚马逊
        
        //移动棋子并释放障碍
        bool validMove = false;
        while (!validMove) 
        {//没有得到可移动位置就一直输入
            cout << "当前你的亚马逊位置: " ;
            for (const auto& amazon : amazons)
            {
                cout << "(" << amazon.x << "," << amazon.y << ") ";
            }
            cout << endl << endl;
            Position from, to, obstacle;

            cout << "输入你要移动的亚马逊棋的坐标 (x y): ";
            cin >> from.x;
            if (from.x == -1)
            {
                gotoMenu();
                return;  
            }

            cin >> from.y;
            bool isValidPos = 0;
            vector<Position> currentBlack_amazons = board.getBlackAmazons();
            for (auto check : currentBlack_amazons)
            {
                if (check == Position(from.x, from.y)) isValidPos = 1;
            }
            if (!isValidPos)
            {
                cout << "无效移动! 请重新输入。" << endl;
                system("timeout /T 2");
                system("cls");
                // 清除错误输入
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');//忽略当前行剩余的所有字符，直到换行符
                return;
            }


            cout << "请输入目标位置的坐标 (x y): ";
            cin >> to.x ;
           

           if (to.x == -1) //切出菜单 
            {
               gotoMenu();
                return;
            }
            cin >> to.y;

      
            if (board.isQueenMoveValid(from, to))
            {
                board.doMoveQueen(from, to);
                board.display();
                
                board.doMoveQueen(to, from);//撤销移动，避免障碍物不合规
               
            }
            else
            {
                cout << "无效移动! 请重新输入。" << endl;
                system("timeout /T 2");
                system("cls");
                // 清除错误输入
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');//忽略当前行剩余的所有字符，直到换行符
                return;
            }


            cout << "输入你要释放的障碍物的位置坐标 (x y): ";
            cin >> obstacle.x ;

            if (obstacle.x == -1)
            {
                gotoMenu();
                return;
            }
            cin >> obstacle.y;
            Move move(from, to, obstacle);
            if (board.makeMove(move))
            {
                validMove = true;
                cout << "移动成功!" << endl;
            }
            else 
            {
                cout << "无效移动! 请重新输入。" << endl;
                system("timeout /T 2");
                system("cls");
                // 清除错误输入
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');//忽略当前行剩余的所有字符，直到换行符
                board.display();
            }
        }
    }

    void aipromaxTurn()
    {
        cout << "AI思考中……" << endl;
        AI_ProMax aipromax(board,board.getCurrentPlayer());
        Move aiMove = aipromax.findBestMove(32, 1300);
        if (aiMove.from.x == -1)
        {
            cout << "白方寄了! 你赢了!" << endl;
            system("timeout /T 3");
            gameRunning = false;
            return;
        }

        if (board.makeMove(aiMove))
        {
            cout << "AI移动: 从(" << aiMove.from.x << "," << aiMove.from.y << ") ";
            cout << "到(" << aiMove.to.x << "," << aiMove.to.y << ") ";
            cout << "放置障碍在(" << aiMove.obstacle.x << "," << aiMove.obstacle.y << ")" << endl;
        }
        //system("timeout /T 3");

    }
    void aipromax1Turn()
    {
        cout << "AI思考中……" << endl;
        AI_ProMax1 aipromax(board, board.getCurrentPlayer());
        Move aiMove = aipromax.findBestMove(100, 1000);
        if (aiMove.from.x == -1)
        {
            cout << "白方寄了! 你赢了!" << endl;
            system("timeout /T 3");
            gameRunning = false;
            return;
        }

        if (board.makeMove(aiMove))
        {
            cout << "AI移动: 从(" << aiMove.from.x << "," << aiMove.from.y << ") ";
            cout << "到(" << aiMove.to.x << "," << aiMove.to.y << ") ";
            cout << "放置障碍在(" << aiMove.obstacle.x << "," << aiMove.obstacle.y << ")" << endl;
        }
        //system("timeout /T 3");

    }















    void aiTurn() 
    {
        
        Move aiMove = ai.getBestMove(board);
       
        if (aiMove.from.x == -1) 
        {
            cout << "白方寄了! 你赢了!" << endl;
            system("timeout /T 3");
            gameRunning = false;
            return;
        }

        if (board.makeMove(aiMove)) 
        {
            cout << "AI移动: 从(" << aiMove.from.x << "," << aiMove.from.y << ") ";
            cout << "到(" << aiMove.to.x << "," << aiMove.to.y << ") ";
            cout << "放置障碍在(" << aiMove.obstacle.x << "," << aiMove.obstacle.y << ")" << endl;
        }
        system("timeout /T 2");
    }

    void saveGame() {
        string filename;
        cout << "输入保存文件名: ";
        cin >> filename;
        board.saveToFile(filename);
    }

    void loadGame() {
        string filename;
        cout << "当前已保存的游戏文件：" << endl;
        system("dir /b /a-d *.");
        cout << "输入要加载的文件名: ";
        cin >> filename;
        if (board.loadFromFile(filename)) {
            gameRunning = true;
            playGame();
        }
    }

    void run() {
        int choice; int difficultychoice;
        do {
            showMenu();
    
            cout << "请选择: ";
            cin >> choice;

            switch (choice) 
            {
            case 1:
                isinMenu = false;
                system("cls");
                cout<< endl;
                cout << "请选择游戏难度：" << endl;
                cout << "1.简单模式" << endl;
                cout << "2.普通模式" << endl;
                cout << "3.困难模式" << endl;
                cout << "4.赛博斗蛐蛐" << endl;
                cin >> difficultychoice;
                switch (difficultychoice)
                {
                   case(1):
                       difficultyChoice = 1;
                       startNewGame();
                       break;
                   case(2):
                       difficultyChoice = 2;
                       startNewGame();
                       break;
                   case(3):
                       difficultyChoice = 3;
                       startNewGame();
                       break;
                   case(4):
                       difficultyChoice = 4;
                       startNewGame();
                       break;
                   default:
                       system("cls");
                       cout << "无效选择!" << endl;
                       system("timeout /T 2");
                       system("cls");
                       break;
                }
               
                break;
            case 2:
                if (gameRunning) 
                {
                    isinMenu = false;
                    system("cls");
                    saveGame();
                }
                else {
                    isinMenu = false;
                    system("cls");
                    cout << "没有正在进行的游戏!" << endl;
                }
                break;
            case 3:
                isinMenu = false;
                system("cls");
                loadGame();
                break;
            case 4:
                system("cls");
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;
               
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;
         
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;
              
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;
              
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;
               
                cout << "谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩! 谢谢游玩!" << endl;

                system("timeout /T 3");
              
                system("taskkill /f /im WindowsTerminal.exe");
                break;
            case 5:
                isinMenu=false;
                system("cls");
                board.display();
               // humanTurn();
                return;
                break;
            default:
                cout << "无效选择!" << endl;
                system("timeout /T 2");
                system("cls");
                break;
            }
        } while (choice != 4&& choice != 5);
    }
};


int main() {

    Game game;
    game.run();
    return 0;

}