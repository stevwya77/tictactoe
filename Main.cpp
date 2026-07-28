
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"


struct Point2D
{
    int x;
    int y;

    bool operator==(const Point2D& other) const {
        return (x == other.x && y == other.y);
    }
};


struct Player
{
    std::string name;
    char symbol;
    bool isWinner = false;
};


struct Choices
{
    std::vector<Point2D> choicePoints;
    int numChoices;
};


Player* currentPlayer;
Player p1;
Player p2;
Choices available;
std::vector<Point2D> winningPoints;

class Dialogue
{
public:

    void setPlayers()
    {
        std::cout << "Player 1: Please enter your name:\n";
        std::cin >> p1.name;
        p1.symbol = 'X';
        std::cout << "Player 2: Please enter your name:\n";
        std::cin >> p2.name;
        p2.symbol = 'O';
    }

    int playerRequest()
    {
        int position;
        bool isNotValid = true;
        std::cout << '\n' << currentPlayer->name << ", your turn.\nYou are: " << currentPlayer->symbol 
        << "\nPlease enter your next position:\n";
        do{
            std::cin >> position;
            if (position > available.numChoices || position < 1)
            {
                std::cout << "Invalid Request. Please choose a different number.\n";
                continue;
            }
            isNotValid = false;
        } while (isNotValid);
        return position;
    }
};


class Gameboard
{
private:
    std::vector<std::vector<char>> board = {
    {' ', '|', ' ', '|', ' '}, 
    {'_', '|', '_', '|', '_'}, 
    {' ', '|', ' ', '|', ' '},
    {'_', '|', '_', '|', '_'},
    {' ', '|', ' ', '|', ' '}
    };
public:
    
    void display_board() const
    {
        std::cout << '\n';
        if (currentPlayer->isWinner == false)
        {  
            for (const auto& row: board)
            {
                    for (char block : row)
                        {
                            std::cout << block;
                        }
                        std::cout << '\n';
            }
        }
        else
        {
            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    if (std::find(winningPoints.begin(), winningPoints.end(), Point2D{i,j}) != winningPoints.end())
                    {
                        if (currentPlayer->symbol == 'X')
                        {
                            std::cout << RED << board[i][j] << RESET;
                        }
                        if (currentPlayer->symbol == 'O')
                        {
                            std::cout << BLUE << board[i][j] << RESET;
                        }
                    }
                    else
                    {
                        std::cout << board[i][j];
                    }
                }
                std::cout << '\n';
            }
        }
    }
    
    void display_choices()
    {
        std::vector<std::vector<char>> choiceBoard = board;
        available.choicePoints.clear();
        
        int count = 1;

        for (int i = 0; i < choiceBoard.size(); i++)
        {
            for (int j = 0; j < choiceBoard[i].size(); j++)
            {
                if (choiceBoard[i][j] == ' ')
                {
                    available.choicePoints.push_back({i, j});
                    choiceBoard[i][j] = '0' + count;
                    count++;
                }
                std::cout << choiceBoard[i][j];
            }
            std::cout << '\n';
        }
        available.numChoices = count - 1;
    }

    int updateBoard(Point2D request, char symbol)
    {   
        if (board[request.x][request.y] != 'X' && board[request.x][request.y] != 'O')
        {
            board[request.x][request.y] = symbol;
            return 1;
        }
        else 
        {
            std::cout << "Invalid request.\n";
            return 0;
        }

    }

    void checkWin(Player* player) const
    {
        Point2D top = {0,0};
        Point2D middle = {2,0};
        Point2D bottom = {4,0};
        for (int i = 0; i < 2; i++)
        {   
            for(int j = 0; j < 3; j++) 
            {
                if (board[top.x][top.y] == player->symbol && board[middle.x][middle.y] == player->symbol && board[bottom.x][bottom.y] == player->symbol)
                {
                    player->isWinner = true;
                    winningPoints = {top, middle, bottom};
                    std::cout << player->name << " wins!!";
                }
                if (i == 0)
                {
                    top.y += 2;
                    middle.y += 2;
                    bottom.y += 2;
                } else 
                {
                    top.x += 2;
                    middle.x += 2;
                    bottom.x += 2;
                }
            }
            top = {0,0};
            middle = {0,2};
            bottom = {0,4};
        }

        top = {0,0};
        middle = {2, 2};
        bottom = {4, 4};
        for (int i = 0; i < 2; i++)
        {   
            if ((board[top.x][top.y]) == player->symbol && board[middle.x][middle.y] == player->symbol && board[bottom.x][bottom.y] == player->symbol)
            {
                player->isWinner = true;
                winningPoints = {top, middle, bottom};
                std::cout << player->name << " wins!!";
            }
            top = {0,4};
            bottom = {4, 0};
        }
    }


};

class Turn {
    protected:
        int turn_ = 1;
    public:
        void checkTurn(Player playerOne, Player playerTwo) const
        {
            if (turn_ % 2 != 0) { 
                currentPlayer = &playerOne; 
            }
            else { 
                currentPlayer = &playerTwo;
            }
        }
    
        void incrementTurn()
        {
            turn_++;
        }
    
        void markPoint(Gameboard& game, int position, char symbol)
        {
            std::map<int, Point2D> mapChoices;
            Point2D request;
    
            for (int i = 1; i <= available.numChoices; i++)
            {
                mapChoices.emplace(i, available.choicePoints[i - 1]);
            }
            request.x = mapChoices.at(position).x; 
            request.y = mapChoices.at(position).y;
            if (game.updateBoard(request, symbol) == 1){
                std::cout << '\n';
            }
        }
    };

Turn turn;
Gameboard game;
Dialogue msg;

int main()
{
    msg.setPlayers();
    do {
        game.display_choices();
        turn.checkTurn(p1, p2);
        int request = msg.playerRequest();
        if (available.numChoices > 0) {turn.markPoint(game, request, currentPlayer->symbol);}
        turn.incrementTurn();
        game.checkWin(currentPlayer);
    } while (currentPlayer->isWinner == false && available.numChoices > 1);
    game.display_board();
    if (available.numChoices <= 1){ std::cout << "\nTie. Please play again!\n";}
    return 0;
}