
#include <iostream>
#include <vector>
#include <map>

struct Point2D
{
    int x;
    int y;
};

struct Player
{
    std::string name;
    char symbol;
};

Player* currentPlayer;
Player p1;
Player p2;

struct Choices
{
    std::vector<Point2D> choicePoints;
    int numChoices;
};

Choices available;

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
    //std::vector<Point2D> choice;
    void display_board() const
    {
        std::cout << '\n';
        for (const auto& row: board)
        {
            for (char block : row)
            {
                std::cout << block;
            }
            std::cout << '\n';
        }
    }

    void display_choices()
    {
        available.choicePoints.clear();
        std::vector<std::vector<char>> choiceBoard = board;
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
        available.numChoices = count;
    }

    int updateBoard(Point2D request, char symbol)
    {   
        if (board[request.x][request.y] == ' ')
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

        for (int i = 1; i < available.numChoices; i++)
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

Turn lol;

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
        std::cout << '\n' << currentPlayer->name << ", your turn.\nYou are: " << currentPlayer->symbol 
        << "\nPlease enter your next position:\n";
        std::cin >> position;
        return position;
    }
};



int main()
{
    Gameboard game;
    Dialogue msg;

    msg.setPlayers();

    do {
        game.display_choices();
        lol.checkTurn(p1, p2);
        int request = msg.playerRequest();
        lol.markPoint(game, request, currentPlayer->symbol);
        lol.incrementTurn();
    } while (true);
    
    return 0;
}