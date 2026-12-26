Releasing
=========

A release is made by pushing a version tag. GitHub Actions then builds Windows, Linux (which also
runs on the Steam Deck) and Android, and publishes them on the Releases page:

- `OdellDownUnder-<version>-windows-x64.zip`
- `OdellDownUnder-<version>-linux-x64.tar.gz`
- `OdellDownUnder-<version>-android.apk`

Each desktop download has the program, `START-HERE.txt` (where the game files go), an empty
`gamefiles` folder, the README and the licenses. The game's own files are never included.

The version
-----------

`VERSION` holds it, and only it: the program shows it (Help > About Odell Port), the APK's
`versionName` is it, and its `versionCode` is made from it (1.2.3 is 10203). Android, and
Obtainium, take a higher `versionCode` as an update, so every release needs a higher version.

To release:

1. Put the new version in `VERSION` (for example `0.4.0`) and what is new in `CHANGELOG.md` under the same number (it is
   the release's text), and commit them on `main`.
2. Tag that commit `v` and the version, and push the tag:

   ```
   git checkout main
   git pull
   git tag v0.4.0
   git push origin v0.4.0
   ```

The release job checks that the tag matches `VERSION`, and stops if it does not.

The Android signing key
-----------------------

Android installs an update only if it is signed with the same key as the app already installed.
Releases are signed with one key, kept as secrets of the repository; builds that are not releases
are signed with Android's debug key, which differs from machine to machine.

Making the key (once): Java's `keytool` makes it (it comes with any JDK, and with Android Studio
in `C:\Program Files\Android\Android Studio\jbr\bin`). It asks for a password: use a long one.
The key's password is the keystore's.

```
keytool -genkeypair -v -keystore odell-release.jks -alias odell -keyalg RSA -keysize 4096 -validity 10000 -dname "CN=wootbeer"
```

Keep `odell-release.jks` out of the repository (`.gitignore` refuses `*.jks`), and keep a copy of
it and its password somewhere safe. If it is lost, no later release can update an installed app:
everyone would have to uninstall it (losing their saves) and install again.

The secrets: on GitHub, the repository's Settings, Secrets and variables, Actions, New repository
secret, four times:

| Secret | Value |
|---|---|
| `ODELL_KEYSTORE_BASE64` | the keystore file in base64 (below) |
| `ODELL_KEYSTORE_PASSWORD` | the password |
| `ODELL_KEY_ALIAS` | `odell` |
| `ODELL_KEY_PASSWORD` | the password again |

The file in base64, on Windows (it goes to the clipboard):

```
[Convert]::ToBase64String([IO.File]::ReadAllBytes("odell-release.jks")) | Set-Clipboard
```

On Linux or macOS: `base64 -w0 odell-release.jks` (macOS: `base64 -i odell-release.jks`).

A version tag whose build cannot find `ODELL_KEYSTORE_BASE64` fails rather than publish an APK
signed with the debug key.

To sign a build on your own machine with the release key, set `ODELL_KEYSTORE` to the
keystore's path and the three other variables above, then `./gradlew assembleRelease`.

Obtainium
---------

In Obtainium, add the app with the repository's address,
`https://github.com/wootbeer/odelldecomp`. It finds the APK in each release, and offers each new
release as an update.
