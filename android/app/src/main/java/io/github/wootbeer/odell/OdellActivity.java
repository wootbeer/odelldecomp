package io.github.wootbeer.odell;

import org.libsdl.app.SDLActivity;

/** The game (libmain.so). Reads the files SetupActivity copied to files/gamefiles. */
public class OdellActivity extends SDLActivity {
    /** The game's variables are set once, when the library is loaded: the next start needs a new process. */
    @Override
    protected void onDestroy() {
        super.onDestroy();
        if (isFinishing())
            System.exit(0);
    }
}
