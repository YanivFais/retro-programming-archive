
package IGame.client.board;

import java.util.*;

public class Res extends java.util.ListResourceBundle {
  static final Object[][] contents = {
	{ "Promote_your_pawn", "Promote your pawn" },
	{ "LOADING_PIECES_", "loading pieces..." },
	{ "LOADING_MASKS_", "loading Masks..." },
	{ "LOADING_BLACK_PIECE", "loading black piece Masks..." },
	{ "LOADING_WHITE_PIECE", "loading white piece Masks..." },
	{ "CREATING_INITIAL", "creating initial position..." },
	{ "Loading_Chessboard", "Loading Chessboard image..." }};

  public Object[][] getContents() {
    return contents;
  }
}