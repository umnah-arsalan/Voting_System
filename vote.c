#include<stdio.h>
#include "vote.h"

int id_checkvoter(int id) {
    FILE *fp = fopen(VOTER_FILE, "rb");
    struct Voter v;

    if (!fp) return 0;

    while (fread(&v, sizeof(struct Voter), 1, fp)) {
        if (v.voter_id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int id_checkcandidate(int id) {
    FILE *fp = fopen(CAND_FILE, "rb");
    struct Candidate c;

    if (!fp) return 0;

    while (fread(&c, sizeof(struct Candidate), 1, fp)) {
        if (c.id == id) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void add_candidate() {
    FILE *fp = fopen(CAND_FILE, "ab");
    FILE *fpr = fopen(RESULT_FILE, "a");
    struct Candidate c;
    int id;

    printf("\nEnter candidate ID: ");
    scanf("%d", &id);

    if (id_checkcandidate(id)) {
        printf("\nID already exists!\n\n");
        printf("Enter candidate ID: ");
        scanf("%d", &id);
    }
    c.id = id;

    printf("Enter candidate Name: ");
    scanf(" %[^\n]", c.name);

    c.votes = 0;

    fwrite(&c, sizeof(struct Candidate), 1, fp);
    fclose(fp);
    fclose(fpr);

    printf("\nCandidate added successfully!\n\n");
}

void cast_vote() {
    FILE *fp = fopen(CAND_FILE, "rb+");
    FILE *fpv = fopen(VOTER_FILE, "ab");

    struct Candidate c;
    struct Voter v;
    int cid, vid, found = 0;

    if (!fp) {
        printf("\nFile doesn't exist!\n\n");
        fclose(fp);
        fclose(fpv);
        return;
    }

    printf("\nEnter voter ID: ");
    scanf("%d", &vid);

    if (id_checkvoter(vid)) {
        printf("\nYou have already voted!\n\n");
        fclose(fp);
        fclose(fpv);
        return;
    }

    printf("Enter candidate id to vote: ");
    scanf("%d", &cid);

    while (fread(&c, sizeof(struct Candidate), 1, fp)) {
        if (c.id == cid) {
            found = 1;
            c.votes++;

            fseek(fp, -sizeof(struct Candidate), SEEK_CUR);
            fwrite(&c, sizeof(struct Candidate), 1, fp);

            v.voter_id = vid;
            fwrite(&v, sizeof(struct Voter), 1, fpv);

            printf("\nVote cast successfully!\n\n");
            break;
        }
    }

    if (!found)
        printf("\nCandidate not found!\n\n");

    fclose(fp);
    fclose(fpv);
}

void show_results() {
    FILE *fp = fopen(CAND_FILE, "rb");
    struct Candidate c;

    printf("\n%-6s %-20s %-6s\n", "ID", "Name", "Votes");
    printf("---------------------------------\n");

    while (fread(&c, sizeof(struct Candidate), 1, fp)) {
        printf("%-6d %-20s %-6d\n",
               c.id, c.name, c.votes);
    }
    printf("\n");

    fclose(fp);
}

void export_results() {
    FILE *fp = fopen(CAND_FILE, "rb");
    FILE *fr = fopen(RESULT_FILE, "w");
    struct Candidate c;

    fprintf(fr, "===== VOTING RESULTS =====\n\n");
    fprintf(fr, "%-6s %-20s %-6s\n", "ID", "Name", "Votes");
    fprintf(fr, "-------------------------------\n");

    while (fread(&c, sizeof(struct Candidate), 1, fp)) {
        fprintf(fr, "%-6d %-20s %-6d\n",
                c.id, c.name, c.votes);
    }

    fclose(fp);
    fclose(fr);

    printf("\nResults exported to %s\n\n", RESULT_FILE);
}
