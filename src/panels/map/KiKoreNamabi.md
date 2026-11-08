 Step 1: Pull the latest code
 git pull

Step 2: Qt 6.8.2 ba tar che newer namano ache kina
Ei modules gulo jate nabanoi thake: Qt Multimedia, Qt Positioning, Qt Sensors, Qt WebSockets, nale kintu ArcGis SDK build o hbena cholbeona, ami jemn 6.10.3 use kri 

Step 3: Ei link e ja https://developers.arcgis.com/qt/downloads/ die download Windows (v300.1.0). Then extract it anywhere but Use the path of the qt300.1.0 folder, jetai sdk folder ta ache

Step 4: Install the Maps and maps folder bole akta folder bana outside src and then put the downloaded maps files jeta ami toke whsp e diechi over there

Step 5: Run this 2 cmds
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 ^
  -DCMAKE_PREFIX_PATH=C:/Qt/6.10.3/msvc2022_64 ^
  -DARCGIS_SDK_DIR=D:/ArcGIS_Maps_SDK_Qt_300.1.0/qt300.1.0
cmake --build build --config Debug

cmake build krte bolchi basically

Step 6: Open a terminal (Command Prompt or PowerShell) in the repo root folder (the one with CMakeLists.txt).
Run this command, replacing C:\Qt\6.10.3\msvc2022_64 with your Qt install folder (the one that contains bin\): 

C:\Qt\6.10.3\msvc2022_64\bin\windeployqt.exe --debug --qmldir src --no-translations build\Debug\mavops.exe build\Debug\EsriCommonQtd.dll

It prints a list of files it copied. That's normal.
Run it again if you delete the build folder, or if the app suddenly won't start with a "DLL not found" / code 0xc0000135 error.

Step 7: run Shift+F5