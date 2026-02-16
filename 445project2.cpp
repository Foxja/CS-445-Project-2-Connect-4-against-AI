#include <cstdlib>
#include <string>
#include <iostream>
#include <ctime>
// Kadin Cooper and Nate Weinstein

using namespace std;

// Variables
int Board[7][6] = {0}; // board -> 7 columns 6 rows, 0,0 is the upper left corner
int CopyBoard[7][6] = {0}; // a copy of the board

int lastChangedC;
int lastChangedR;

string CurrentSequence = "";

int maxScoreFound = 0;

bool isP1 = true; // Boolean value to track if its P1 or P2 playing
bool isWinner = false; // tracks if the game has been won, the main loop ends if it is true
bool isDraw = false;


int numSquaresFilled = 0; // counts how many squares are filled, for our tie-condition
int p1currentScore; // tracks the score of player 1
int p2currentScore; // tracks the score of player 2
int overallScore; // Tracks current store of p1 - p2 and vice versa

int fourinarowscore = 5000;
int threeinarowscore = 50;
int twoinarowscore = 15;


// AI complexity allowing athe AI to recurse this many times (or think this far ahead)
int minmaxlvl = 4;
int alpha = -1000000;
int beta = 1000000;

int nodesEvaluated;

//Prints all current board values (or array)
void Show_board(int Zoard[7][6]){
    for (int row = 0; row < 6; row++){
        for(int col = 0; col < 7; col++){
            cout << "  ";
            if (Zoard[col][row] == 1) {
                cout << "\033[31m" << Zoard[col][row] << "\033[0m";
            } else if (Zoard[col][row] == 2) {
                cout << "\033[34m" << Zoard[col][row] << "\033[0m";
            } else {
                cout << "\033[37m" << Zoard[col][row] << "\033[0m";
            }
        }
        cout << endl;
    }
}

// sets board 2 to a copy of board 1
void return_board(int Zoard[7][6], int CopyZoard[7][6]){
    for (int row = 0; row < 6; row++){
        for(int col = 0; col < 7; col++){
            CopyZoard[col][row] = Zoard[col][row];
        }
    }
}

// a helper function for the heuristic score, when given a matrix and a value you are searching for, it finds the number of occurences in that
// matrix
int countForVar(int countingArray[], int valLookingFor, int iterations) {
    int count = 0;
    for(int i = 0; i < iterations; i++) {
        if(countingArray[i] == valLookingFor) {
            count++;
        }
    }
    return count;
}

// Checks current boardstate, whether each player is winning or not, changing the boolean 'isWinner' to true, allowing for continuation
// of our code
int check_bd_state(int Zoard[7][6]){
    int boardWindow[4];
    int playerPiece;
    bool isWinner2 = false;
    if(isP1) {
        playerPiece = 1;
    } else {
        playerPiece = 2;
    }
    // Horizontal values
    for (int i = 0; i < 4; i++) {
		for (int k = 0; k < 6; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i+z][k];
            }
            if(countForVar(boardWindow, playerPiece, 4) == 4) {
                isWinner2 = true;
            }
        }
    }
    // Vertical values
	for (int i = 0; i < 7; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i][k+z];
            }
            if(countForVar(boardWindow, playerPiece, 4) == 4) {
                isWinner2 = true;
            }
        }
    }
    // Diagonal left values
	for (int i = 3; i < 7; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i-z][k+z];
            }
            if(countForVar(boardWindow, playerPiece, 4) == 4) {
                isWinner2 = true;
            }
        }
    }
    // Diagonal right values
    for (int i = 0; i < 4; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i+z][k+z];
            }
            if(countForVar(boardWindow, playerPiece, 4) == 4) {
                isWinner2 = true;
            }
        }
    }
    return isWinner2;
}

// process an input from a player and make the change on a board
int processInput(int Zoard[7][6], int col, int currentPlayer){
    if(col < 0 || col > 7) { // edgecase if the column is outside the scope of the board
        return -2;
    }
    if(Zoard[col][0] != 0) { // edgecase if the column is full
        return -3;
    }
    for(int i = 0; i < 6; i++) {
        if(Zoard[col][i + 1] != 0 || i == 5) {
            if (currentPlayer == 1) {
                Zoard[col][i] = 1;

            } else {
                Zoard[col][i] = 2;
            }
            return 1;
        }
    }
    return -1;
}

// calculates the heuristic score for a player
int eval_player_bd_state(int Zoard[7][6], int player_num) {
    int Boardstate = 0;
    int boardWindow[4];

	for (int i = 0; i < 7; i++) {
		for (int k = 0; k < 6; k++) {
            if(Zoard[i][k] == player_num) {
                Boardstate += (4 - abs(i-3));
            }
        }
    }
    // Horizontal values
	for (int i = 0; i < 4; i++) {
		for (int k = 0; k < 6; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i+z][k];
            }
            if(countForVar(boardWindow, player_num, 4) == 4) {
                Boardstate += fourinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 3 && countForVar(boardWindow, 0, 4) == 1) {
                Boardstate += threeinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 2 && countForVar(boardWindow, 0, 4) == 2) {
                Boardstate += twoinarowscore;
            }
        }
    }

    // Vertical values
	for (int i = 0; i < 7; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i][k+z];
            }
            if(countForVar(boardWindow, player_num, 4) == 4) {
                Boardstate += fourinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 3 && countForVar(boardWindow, 0, 4) == 1) {
                Boardstate += threeinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 2 && countForVar(boardWindow, 0, 4) == 2) {
                Boardstate += twoinarowscore;
            }
        }
    }
    // Diagonal left values
	for (int i = 3; i < 7; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i-z][k+z];
            }
            if(countForVar(boardWindow, player_num, 4) == 4) {
                Boardstate += fourinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 3 && countForVar(boardWindow, 0, 4) == 1) {
                Boardstate += threeinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 2 && countForVar(boardWindow, 0, 4) == 2) {
                Boardstate += twoinarowscore;
            }
        }
    }

    // Diagonal right values
    for (int i = 0; i < 4; i++) {
		for (int k = 0; k < 3; k++) {
            for(int z = 0; z < 4; z++) {
                boardWindow[z] = Zoard[i+z][k+z];
            }
            if(countForVar(boardWindow, player_num, 4) == 4) {
                Boardstate += fourinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 3 && countForVar(boardWindow, 0, 4) == 1) {
                Boardstate += threeinarowscore;
            } else if (countForVar(boardWindow, player_num, 4) == 2 && countForVar(boardWindow, 0, 4) == 2) {
                Boardstate += twoinarowscore;
            }

        }
    }
    return Boardstate;
}

int selectBestMove(int Zoard[7][6], int player_num) {
    int topMove = -1;
    int currentMoveScore;
    int topMoveScore = 0;
    for (int h = 0; h < 7; h++) {
        return_board(Zoard, CopyBoard);
        processInput(CopyBoard,h, player_num);
        currentMoveScore = eval_player_bd_state(CopyBoard,player_num);
        if (topMoveScore < currentMoveScore) {
            topMove = h;
            topMoveScore = currentMoveScore;
        }
    }
    return topMove;
}

// minimax lmaoooooooo
// first int = the column to make a move in
// second int = the score of that column
tuple<int, int> minimax(int depth, int Zoard[7][6], int playerNum, int h, int playerCheckingFor, int alpha, int beta) {

        int minVal = 1000000;
        int maxVal = -1000000;
        int bestCol;
        nodesEvaluated++;
        string sequence = "";


        // Copies current board to act upon each iteration
        int newBoard[7][6] = {0};
        for (int row = 0; row < 6; row++){
            for(int col = 0; col < 7; col++){
                newBoard[col][row] = Zoard[col][row];
            }
        }



//Base case, while depth is still equal to h, evaluates current board val's for both AI and Human player,
    if(depth == h) {
        if (playerCheckingFor == 2){
            int val = eval_player_bd_state(newBoard, 2) - eval_player_bd_state(newBoard, 1);
            cout << val << endl;
            Show_board(newBoard);
            cout << endl;
            if(maxScoreFound < val) {
                maxScoreFound = val;
                //cout << "Max Score: " << maxScoreFound << endl;
                //Show_board(newBoard);
                //cout << endl;
            }
            return {3, val};
        } else {
            int val = eval_player_bd_state(newBoard, 1) - eval_player_bd_state(newBoard, 2);
            cout << val << endl;
            Show_board(newBoard);
            cout << endl;
            if(maxScoreFound < val) {
                maxScoreFound = val;
                //cout << "Max Score: " << maxScoreFound << endl;
                //Show_board(newBoard);
                //cout << endl;
            }
            return {3, val};

        }
    }

    if(playerNum == 1) {
        int currVal;
        int lastBest;
        for(int i = 0; i < 7; i++) {

            for (int row = 0; row < 6; row++){
                for(int col = 0; col < 7; col++){
                    newBoard[col][row] = Zoard[col][row];
                }
            }

            processInput(newBoard, i, 1);
            if (check_bd_state(newBoard) != 0) {
                //cout << "skipping ahead" << endl;
                auto [lastBest,currVal] = minimax(h, newBoard, 2, h, playerCheckingFor, alpha, beta);
            } else {
                auto [lastBest,currVal] = minimax(depth + 1, newBoard, 2, h, playerCheckingFor, alpha, beta);
            }

            if (depth == 0) {
                //cout << endl << currVal << endl;
            }
            if(minVal > currVal) {
                minVal = currVal;
                bestCol = i;
                //cout << i << " | " << minVal << endl;
            } else if (minVal == currVal && rand() % 2 == 0) {
                //minVal = currVal;
                //bestCol = i;
            }

            beta = min(beta, minVal);

            if(alpha>=beta) {
                break;
            }
        }
    }
    else if(playerNum == 2) {
        int currVal;
        int lastBest;
        for(int i = 0; i < 7; i++) {
            for (int row = 0; row < 6; row++){
                for(int col = 0; col < 7; col++){
                    newBoard[col][row] = Zoard[col][row];
                }
            }

            processInput(newBoard, i, 2);
            if (check_bd_state(newBoard) != 0) {
                //cout << "skipping ahead" << endl;
                auto [lastBest,currVal] = minimax(h, newBoard, 1, h, playerCheckingFor, alpha, beta);
            } else {
                auto [lastBest,currVal] = minimax(depth + 1, newBoard, 1, h, playerCheckingFor, alpha, beta);
            }
            if (depth == 0) {
                //cout << endl << currVal << endl;
            }
            if(maxVal < currVal) {
                maxVal = currVal;
                bestCol = i;
                //cout << i << " | " << maxVal << endl;
            } else if (maxVal == currVal && rand() % 2 == 0) {
                //maxVal = currVal;
                //bestCol = i;
            }

            alpha = max(alpha, maxVal);

            if(alpha >= beta) {
                break;
            }
        }
    }
    if (depth == 0) {
        if (playerNum == 1) {
            //cout << endl << minVal << endl << endl;
        } else if (playerNum == 2) {
            //cout << endl << maxVal << endl << endl;
        }
        //return bestCol; // Should hypothetically return the column to be played
    }
        if (depth == 1) {
            cout << endl;
        if (playerNum == 1) {
            //cout << endl << minVal << endl;
        } else if (playerNum == 2) {
            //cout << endl << maxVal << endl;
        }
        //return bestCol; // Should hypothetically return the column to be played
    }

    if (playerNum == 1) {
        cout << minVal << endl;
        return {bestCol, minVal};
    } else if (playerNum == 2) {
        cout << maxVal << endl;
        return {bestCol, maxVal};
    }

    return {-100, -100};
}


//main code that runs the game
void Play_Game(){

    int player_input;

    while(isWinner == false){
        cout << "Player Input Move: ";

        int isValidResponse = 0;

        selectBestMove(Board, 1);

        cin >> player_input;
        player_input = player_input - 1;
        if(isP1) {
            isValidResponse = processInput(Board, player_input, 1);
        } else {
            isValidResponse = processInput(Board, player_input, 2);
        }

        while (isValidResponse != 1) {
            cin >> player_input;
            if(isP1) {
                isValidResponse = processInput(Board, player_input, 1);
            } else {
                isValidResponse = processInput(Board, player_input, 2);
            }
        }
        numSquaresFilled++;

        cout << "  1  2  3  4  5  6  7" << endl;
        Show_board(Board);

        p1currentScore = eval_player_bd_state(Board, 1);
        p2currentScore = eval_player_bd_state(Board, 2);
        overallScore = p1currentScore - p2currentScore;

        cout << p1currentScore << " - " << p2currentScore << " = " << overallScore << endl;

        isWinner = check_bd_state(Board);

        if(numSquaresFilled >= 42 && !isWinner) {
            isDraw = true;
        }

        if(isWinner == true) {
            if(isDraw) {
                cout << "The game is a Draw!" << endl;
            } else if(isP1) {
                cout << "Player 1 Wins!" << endl;
            } else {
                cout << "Player 2 Wins!" << endl;

            }
        }
        isP1 = !isP1;
    }

}

void Play_Game_Against_AI(){

    int player_input;
    int isValidResponse;
    int scoreVal;


    while(isWinner == false){

        if(isP1) {
            cout << "Player Input Move: ";

            isValidResponse = 0;

            cin >> player_input;
            player_input = player_input-1;
            isValidResponse = processInput(Board, player_input, 1);
            numSquaresFilled++;

            while (isValidResponse != 1) {
                cin >> player_input;
                isValidResponse = processInput(Board, player_input, 1);

            }

            cout << endl << "  1  2  3  4  5  6  7" << endl;
            Show_board(Board);

            p1currentScore = eval_player_bd_state(Board, 1);
            p2currentScore = eval_player_bd_state(Board, 2);
            overallScore = p1currentScore - p2currentScore;

            cout << p1currentScore << " - " << p2currentScore << " = " << overallScore << endl;

            isWinner = check_bd_state(Board);

            if(numSquaresFilled >= 42 && !isWinner) {
                isDraw = true;
            }

            if(isWinner == true) {
                if(isDraw) {
                    cout << "The game is a Draw!" << endl;
                } else if(isP1) {
                    cout << "Player 1 Wins!" << endl;
                } else {
                    cout << "Player 2 Wins!" << endl;

                }
            }
            isP1 = !isP1;
        } else {


            // AI turn!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

            cout << "AI Input Move: ";

            isValidResponse = 0;
            maxScoreFound = 0;
            nodesEvaluated = 0;
            auto [player_input, scoreVal] = minimax(0, Board, 2, minmaxlvl, 2, alpha, beta);
            cout << player_input << ", score: " << scoreVal << " Num Nodes Evaluated: " << nodesEvaluated << endl;
            isValidResponse = processInput(Board, player_input, 2);
            lastChangedC = player_input;

            while (isValidResponse != 1) {
                player_input = rand() % 7;
                isValidResponse = processInput(Board, player_input, 2);
                lastChangedC = player_input;
            }
            cout << player_input << endl;



            cout << "  1  2  3  4  5  6  7" << endl;
            Show_board(Board);

            p1currentScore = eval_player_bd_state(Board, 1);
            p2currentScore = eval_player_bd_state(Board, 2);
            overallScore = p1currentScore - p2currentScore;

            cout << p1currentScore << " - " << p2currentScore << " = " << overallScore << endl;

            isWinner = check_bd_state(Board);

            if(numSquaresFilled >= 42 && !isWinner) {
                isDraw = true;
            }

            if(isWinner == true) {
                if(isDraw) {
                    cout << "The game is a Draw!" << endl;
                } else if(isP1) {
                    cout << "Player 1 Wins!" << endl;
                } else {
                    cout << "Player 2 Wins!" << endl;

                }
            }
            isP1 = !isP1;
        }
    }

}


int main() {
    string g_type = "";

    cout << "Would you like to play against a Human? Or AI?" << endl;
    cout << "Input Game Selection: ";
    cin >> g_type;


    if(g_type == "Human" || g_type == "human" || g_type == "H" || g_type == "h" ){
        srand(time(0));
        isP1 = rand() % 2;

        int start_board[7][6] ={0};
        cout << "  1  2  3  4  5  6  7" << endl;
        Show_board(start_board);
        if(isP1) {
            cout << "Player 1";
        } else {
            cout << "Player 2";
        }
        cout << ", give a number between 1-7, 1 is the start and 7 is the end!" << endl;
        Play_Game();

    }
    else if(g_type == "AI" || g_type == "ai" || g_type == "Ai" || g_type == "aI" ){
        srand(time(0));
        isP1 = rand() % 2;

        int start_board[7][6] ={0};
        cout << "  1  2  3  4  5  6  7" << endl;
        Show_board(start_board);
        if(isP1) {
            cout << "Human goes first" << endl;
        } else {
            cout << "AI goes first" << endl;
        }
        cout << "Give a number between 1-7, 1 is the start and 7 is the end!" << endl;
        Play_Game_Against_AI();
    }
    else{
        cout << "Invalid Response!" << endl << "Please try again:" << endl;
        main();
    }

    return EXIT_SUCCESS;
}

