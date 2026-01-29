#ifndef VOTE_H
#define VOTE_H

#define CAND_FILE "candidates.dat"
#define VOTER_FILE "voters.dat"
#define RESULT_FILE "results.txt"

struct Candidate {
    int id;
    char name[30];
    int votes;
};

struct Voter {
    int voter_id;
};

int id_checkvoter(int id);
int id_checkcandidate(int id);
void add_candidate(void);
void cast_vote(void);
void show_results(void);
void export_results(void);

#endif