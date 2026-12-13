# LifeLink

LifeLink is a desktop app for finding available blood donors and organizing blood requests in Bangladesh. It runs offline with **C++17, Qt 6 and SQLite**. The entire app, including its map data, lives in [LifeLink.cpp](LifeLink.cpp).

[Build on Windows](#windows) · [Build on Linux](#linux) · [Try the demo](#try-the-demo) · [Run tests](#run-tests)

![Six available A+ donors within 10 km of Mirpur, Dhaka, sorted by distance beside an offline map](docs/screenshots/donor-search.png)

## Try the demo

After launching LifeLink, choose **Explore the demo** on the sign-in screen. You can try 48 fictional donor profiles and eight blood requests without creating an account. Signing out discards demo changes.

1. Start with **A+** near **Mirpur, Dhaka**. Change the radius to **5 km**, then choose **Widen radius** to see more matches.
2. Click an area to move the search center. Drag the map to pan, scroll to zoom, or click a grouped red pin to see individual locations.
3. Open **Requests** and select **Urgent only**. Select a request and choose **Find donors** to reuse its blood group and area.
4. Mark one of your requests **Fulfilled** or choose **Cancel request**. Switch to **My history** to find it again.

![Blood requests sorted by urgency with a grouped marker on the Bangladesh map](docs/screenshots/requests.png)

## Build and run

Clone the repository or [download the source ZIP](https://github.com/creativekamrul/LifeLink/archive/refs/heads/main.zip) and extract it. Run the platform-specific commands from the folder containing `LifeLink.cpp`.

```sh
git clone https://github.com/creativekamrul/LifeLink.git
cd LifeLink
```

Use a C++17 compiler and Qt 6.5 or newer with Widgets, Network, SQL and the SQLite driver. Qt Network provides the password hashing function. No database server, map key or online account is required.

### Windows

Tested with Qt 6.8.3 and MinGW 13.1 (64-bit). In the [Qt installer](https://www.qt.io/download-qt-installer-oss), select the **MinGW 64-bit desktop kit** and its matching **MinGW compiler** under developer tools.

Open PowerShell in the project folder. Adjust the first two paths to match your installation, then run the block in the same window.

```powershell
$qt = "C:\Qt\6.8.3\mingw_64"
$mingw = "C:\Qt\Tools\mingw1310_64"
$env:Path = "$mingw\bin;$qt\bin;$env:Path"
$includes = @("QtCore", "QtGui", "QtWidgets", "QtNetwork", "QtSql") |
    ForEach-Object { "-I$qt\include\$_" }

g++ -std=c++17 LifeLink.cpp "-I$qt\include" @includes "-L$qt\lib" `
    -lQt6Widgets -lQt6Gui -lQt6Network -lQt6Sql -lQt6Core -o LifeLink.exe
.\LifeLink.exe
```

To launch from a new PowerShell window, repeat the first three lines to put Qt and MinGW on the session path, then run `.\LifeLink.exe`. To run by double-clicking, close the app and run `windeployqt --release --compiler-runtime .\LifeLink.exe` in the configured shell. Keep the generated DLLs and plugin folders with the executable.

### Linux

For Ubuntu 24.04 or another Debian-based distribution providing Qt 6.5 or newer, use the following commands. The Linux build has not been tested here.

```bash
sudo apt update
sudo apt install g++ pkg-config qt6-base-dev libqt6sql6-sqlite
pkg-config --modversion Qt6Widgets
g++ -std=c++17 LifeLink.cpp -o LifeLink $(pkg-config --cflags --libs Qt6Widgets Qt6Network Qt6Sql)
./LifeLink
```

## Run tests

The built-in checks use a temporary SQLite database. They cover sign-in, saved records after reopening the database, donor availability, distance sorting, request ownership, urgency filters and demo isolation.

| Platform | Command |
| --- | --- |
| Windows PowerShell | `.\LifeLink.exe --test` |
| Linux desktop | `./LifeLink --test` |
| Linux without a display | `QT_QPA_PLATFORM=offscreen ./LifeLink --test` |

A successful run prints `LifeLink checks passed` and exits with code 0.

## Local accounts and storage

Choose **Create an account** for persistent records. Donors can update their last donation date and availability. Recipients can search by exact blood group, filter by name or area, and post requests. To try both roles, create two accounts under the same operating-system user.

LifeLink saves `lifelink.sqlite` in the local application data folder, typically `%LOCALAPPDATA%\LifeLink` on Windows or `~/.local/share/LifeLink` on Linux. Accounts on different computers do not sync. A new database starts empty.

> **For coursework only.** Use fictional contact details. The SQLite file is unencrypted. Signed-in users can see open request details, and matching recipients can see available donors’ contact information. Distances are estimates between area centers. The app does not verify medical eligibility or compatibility.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| `g++` is missing or Qt headers cannot be found | Check the kit paths and make sure the compiler matches the Qt kit. On Linux, check the Qt version with the command above. |
| Windows reports a missing Qt DLL or platform plugin | Launch from the configured PowerShell session or deploy the runtime files with `windeployqt`. |
| SQLite driver is missing | Check for `plugins\sqldrivers\qsqlite.dll` in the Windows Qt kit or install `libqt6sql6-sqlite` on Linux. |
| No donors appear | Try the demo, widen the radius, or sign in as a donor and enable **Available to donate**. |

## Map data and credits

- The 571 area centers include districts and upazilas from [Bangladesh Geocode](https://github.com/nuhil/bangladesh-geocode) by Nuhil Mehdy and additional Dhaka locations from [LatLong.net](https://www.latlong.net/country/bangladesh-19.html). The dataset’s MIT notice is included in the source.
- The 64 district outlines were simplified and quantized from the [2020 Bangladesh ADM2 dataset via geoBoundaries](https://www.geoboundaries.org/api/current/gbOpen/BGD/ADM2/), credited to the Bangladesh Bureau of Statistics and OCHA ROAP under [CC BY 3.0 IGO](https://creativecommons.org/licenses/by/3.0/igo/).
