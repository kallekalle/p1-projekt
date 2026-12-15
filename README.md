# P1 Project: Fair Matching
This program assigns children to daycare institutions through child-proposing deferred acceptance. Institutions rank applicants by points.

<img width="456" height="800" alt="Recording2026-12-15at13 29 52-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/2a2c6a08-0792-4499-8957-95e3c62768f7" />

<img width="800" height="558" alt="Recording2026-12-15at13 42 07-ezgif com-video-to-gif-converter" src="https://github.com/user-attachments/assets/b2dd274f-be82-4db1-9302-ebf8278ac58a" />

<img width="281" height="439" alt="Screenshot 2026-12-15 at 13 43 02" src="https://github.com/user-attachments/assets/18501a25-32a1-484d-b276-ca222737e6ca" />


## Build and run 
The program requires a C11 compiler and Cmake 3.14+. The working directory must be the root folder.
<img width="270" height="67" alt="Screenshot 2026-12-15 at 13 03 51" src="https://github.com/user-attachments/assets/9b5a59ba-1d31-4be8-a378-07c5f6909400" />

It comes preloaded with synthetic children datasets, along with one adapted institution dataset, however the program supports any tsv-files that fulfill the following formatting:

#### Children datasets
<img width="1153" height="43" alt="Screenshot 2026-12-15 at 13 07 11" src="https://github.com/user-attachments/assets/9774e396-24ff-4dd1-9e55-0352c26c5541" />
<sup> ... First row must be: *Name\tCPR-number\tSiblings\tPreference 1\tPreference 2\tPreference 3\tPreference 4\tPreference 5\tSpecial needs\tApplication date*, where \t is a tabulator.</sup>

#### Institution datasets

<img width="283" height="47" alt="Screenshot 2026-12-15 at 13 11 51" src="https://github.com/user-attachments/assets/cee987f1-7ff2-43f8-988b-21aba2553b52" />

<sup> ... *Index\tName\tCapacity* <br> Note: the program only supports one institution dataset at a time, so the file must be named *institutions.tsv* and exist in the root directory. </sup>



## Input
Both files are tab seperated with a header row:
- 'institutions.tsv': index, name, capacity
- 'children/*.tsv': name, CPR number, sibling institution index (-1 if none), five preference indexes, special needs (0/1), application date (DDMMYYYY)

## Output
Results go to round_results/, which is cleared each run: one round_n_results per round, usassigned children and some statistics are also printed.
If you want to save certain round results, then move the files from the folder after the program has run.

## Authors
Lucas Bengtson, Kalle Siegenfeldt, Simon Uldahl, William Nissen, Magnus Kjærgaard Smith, Noah Thomsen

