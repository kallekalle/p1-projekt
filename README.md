# P1 Projekt: Fair Matching
This program assigns children to daycare institutions through child-proposing deferred acceptance. Institutions rank applicants by points.

## Build and run 
The program requires a C11 compiler and Cmake 3.14+. Run it from the repository root. It requires tsv files for children and institution. The children tsv file must be in the children directory while the institutions tsv, just in the root.

## Input
Both files are tab seperated with a header row:
- 'institutions.tsv': index, name, capacity
- 'children/*.tsv': name, CPR number, sibling institution index (-1 if none), five preference indexes, special needs (0/1), application date (DDMMYYYY)

## Output
Results go to round_results/, which is cleared each run: one round_n_results per round, usassigned children and some statistics are also printed.

## Authors
Lucas Bengtson, Kalle Siegenfeldt, Simon Uldahl, William Nissen, Magnus Kjærgaard Smith, Noah Thomsen

