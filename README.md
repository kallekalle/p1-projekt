# P1 Project: Fair Matching
This program assigns children to daycare institutions through child-proposing deferred acceptance. Institutions rank applicants by points.

<img width="450" alt="Recording2026-12-15at13 42 07-ezgif com-video-to-gif-converter" src="assets/demo.gif" /><img width="179" alt="Recording2026-12-15at13 29 52-ezgif com-video-to-gif-converter" src="assets/demo-results.gif" />


## Build and run 
The program requires a C11 compiler and Cmake 3.14+. The working directory must be the root folder.
<img width="270" height="67" alt="Screenshot 2026-12-15 at 13 03 51" src="assets/build.png" />

It comes preloaded with synthetic children datasets, along with one adapted institution dataset, however the program supports any tsv-files that fulfill the following formatting:


## Input
Both files are tab separated with an obligatory header row:
- **institutions.tsv**: index, name, capacity <br> <img width="283" height="47" alt="Screenshot 2026-12-15 at 13 11 51" src="assets/institutions.png" /> <br> <sup> Note: the program only supports one institution dataset at a time, so the file must be named *institutions.tsv* and exist in the root directory. </sup> <br>
- **/children/childrenX.tsv**: name, CPR-number, sibling institution index (-1 if none), five preference indexes, special needs (0/1), application date (DDMMYYYY) <br> <img width="1153" height="43" alt="Screenshot 2026-12-15 at 13 07 11" src="assets/children.png" />

For using custom children and/or institution files, they must meet these requirements

## Output
Results go to round_results/, which is cleared each run: one round_n_results per round, usassigned children and some statistics are also printed.

<img width="220" alt="Screenshot 2026-12-15 at 13 43 02" src="assets/output-1.png" /><img width="245" alt="Screenshot 2026-12-15 at 13 48 36" src="assets/output-2.png" />


If certain round results are to be saved, then move the files from the folder after the program has terminated.

## Authors
Lucas Bengtson, Kalle Siegenfeldt, Simon Uldahl, William Nissen, Magnus Kjærgaard Smith, Noah Thomsen

