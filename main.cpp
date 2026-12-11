#include <bits/stdc++.h>
#include "cess_engine.hpp" ///ENGINE FILE
using namespace std;
///THIS IS A CHESS ENGINE DUBBED AS CESS/ENGINE
///MADE BY FIRLANCE, AKA github.com/made-in-abyss/
///I CLAIM FULL CREDIT
///PLS DO NOT DISTRIBUTE

int main()
{
    //initialize the board
    board b;
    //get the best move (depth >6 = explode)
    pair<valid_move,float> best_move = b.get_best_move(b,6,b.turn);
    best_move.first.output();
    //moves something
    b = b.assume_move(best_move.first);
    //get rating
    float rating = b.rating();
    //get all moves
    vector<valid_move> mvs = b.get_all_moves(b.turn);
}
