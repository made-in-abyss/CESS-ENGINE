# CESS-ENGINE
A chess evaluation engine made directly in C++, wrote by hand.
Uses g++

//initialize the board
board b;
//get the best move (depth >5 = explode)
pair<valid_move,float> best_move = b.get_best_move(b,3,b.turn);
best_move.first.output();
//moves something
b = b.assume_move(best_move.first);
//get rating
float rating = b.rating();
//get all moves
vector<valid_move> mvs = b.get_all_moves(b.turn);
