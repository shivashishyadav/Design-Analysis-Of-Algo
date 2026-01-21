@echo off
echo =========================================
echo CLEANING OLD DATASETS AND RESULTS
echo =========================================

if exist datasets rmdir /s /q datasets
if exist results rmdir /s /q results

echo =========================================
echo STEP 1: GENERATING 100 DATASETS (PYTHON)
echo =========================================

cd python
python R_No_58_P1_ShivashishYadav_GenerateDatasets.py
cd ..

echo =========================================
echo STEP 2: COMPILING C++ CODE (GCC 6.3)
echo =========================================

cd cpp
g++ -std=gnu++11 R_No_58_P1_ShivashishYadav.cpp -o insertion_sort
if errorlevel 1 (
    echo C++ Compilation Failed
    pause
    exit /b
)

echo =========================================
echo STEP 3: RUNNING C++ SORT ENGINE
echo =========================================

insertion_sort
cd ..

echo =========================================
echo STEP 4: GENERATING PLOTS (PYTHON)
echo =========================================

cd python
python R_No_58_P1_ShivashishYadav_PlotGraphs.py
cd ..

echo =========================================
echo ALL TASKS COMPLETED SUCCESSFULLY
echo =========================================
pause
