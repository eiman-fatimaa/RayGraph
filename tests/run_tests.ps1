$ErrorActionPreference = "Stop"

$root = Split-Path $PSScriptRoot -Parent
Push-Location $root
try {
    & g++ -std=c++11 -Wall -o beam.exe main.cpp
    if ($LASTEXITCODE -ne 0) { throw "Main program build failed" }

    & g++ -std=c++11 -Wall -o tests\queue_test.exe tests\queue_test.cpp
    if ($LASTEXITCODE -ne 0) { throw "Queue test build failed" }
    & tests\queue_test.exe
    if ($LASTEXITCODE -ne 0) { throw "Queue tests failed" }

    & g++ -std=c++11 -Wall -o tests\avl_test.exe tests\avl_test.cpp
    if ($LASTEXITCODE -ne 0) { throw "AVL test build failed" }
    & tests\avl_test.exe
    if ($LASTEXITCODE -ne 0) { throw "AVL tests failed" }

    & g++ -std=c++11 -Wall -o tests\tracer_test.exe tests\tracer_test.cpp
    if ($LASTEXITCODE -ne 0) { throw "Tracer test build failed" }
    & tests\tracer_test.exe
    if ($LASTEXITCODE -ne 0) { throw "Tracer tests failed" }

    $valid = @("tests\valid_basic.txt", "tests\valid_4x4.txt", "tests\loop.txt", "tests\splitter.txt", "tests\wall.txt", "tests\laser_edge.txt")
    foreach ($file in $valid) {
        Write-Host "`n== $file =="
        & .\beam.exe $file
        if ($LASTEXITCODE -ne 0) { throw "$file failed to trace" }
    }

    $invalid = @("tests\invalid_empty.txt", "tests\invalid_no_laser.txt", "tests\invalid_two_lasers.txt", "tests\invalid_uneven.txt", "tests\invalid_unknown_char.txt", "tests\invalid_wide.txt", "tests\invalid_tall.txt")
    foreach ($file in $invalid) {
        Write-Host "`n== $file =="
        & .\beam.exe $file
        if ($LASTEXITCODE -eq 0) { throw "$file was accepted" }
    }
} finally {
    Pop-Location
}
