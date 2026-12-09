#ifndef SCHOOL_H
#define SCHOOL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_PATH "database.csv"
#define MAX_STR 128
#define MAX_COLS 9
#define MAX_LINE 1024
#define MAX_TEACHER_RECORDS 128

typedef enum {
    ROLE_NONE = 0,
    ROLE_ADMIN,
    ROLE_ENSEIGNANT,
    ROLE_ETUDIANT
} UserRole;

typedef struct {
    UserRole role;
    char id[MAX_STR];
    char nom[MAX_STR];
    char prenom[MAX_STR];
    char filiere_id[MAX_STR];
} Session;

typedef struct {
    char id[MAX_STR];
    char nom[MAX_STR];
    char chef_filiere[MAX_STR];
    int student_count;
} Filiere;

typedef struct {
    char id[MAX_STR];
    char nom_module[MAX_STR];
    char filiere_id[MAX_STR];
    char enseignant_id[MAX_STR];
} Module;

typedef struct {
    int record_index;
    char etudiant_id[MAX_STR];
    char nom[MAX_STR];
    char prenom[MAX_STR];
    char module_id[MAX_STR];
    char valeur[32];
} TeacherNoteRecord;

typedef struct {
    int record_index;
    char etudiant_id[MAX_STR];
    char nom[MAX_STR];
    char prenom[MAX_STR];
    char module_id[MAX_STR];
    char date[64];
    char duree[16];
    char justifiee[8];
} TeacherAbsenceRecord;

/* Core CSV & Automatic Authentication (main.c) */
void trim_newline(char *str);
int split_csv_row(char *line, char *out_cols[MAX_COLS]);
int db_append_row(const char *fields[MAX_COLS]);
int db_authenticate_auto(const char *id, const char *password, Session *out);
int school_ui_main(int argc, char **argv);

/* Filiere operations (filiere.c) */
void filiere_add(const Filiere *f);
int filiere_update_student_count(const char *filiere_id, int delta);
void filiere_format_all(char *out_buf, size_t buf_size);
void filiere_format_edt(const char *filiere_id, char *out_buf, size_t buf_size);

/* Module operations (module.c) */
void module_add(const Module *m);
void module_format_all(char *out_buf, size_t buf_size);

/* Admin operations (admin.c) - Add, Modify, Delete */
void admin_add_enseignant(const char *id, const char *nom, const char *prenom,
                          const char *specialite, const char *password);
void admin_add_etudiant(const char *id, const char *nom, const char *prenom,
                        const char *password, const char *filiere_id);
void admin_add_edt(const char *filiere_id, const char *module_id, const char *enseignant_id,
                   const char *jour, const char *creneau, const char *salle);
int admin_delete_record(const char *record_type, const char *id);
int admin_modify_etudiant(const char *id, const char *nom, const char *prenom,
                           const char *password, const char *filiere_id);
int admin_modify_enseignant(const char *id, const char *nom, const char *prenom,
                             const char *specialite, const char *password);
int admin_modify_filiere(const char *id, const char *nom, const char *chef_filiere);
int admin_modify_module(const char *id, const char *nom_module,
                         const char *filiere_id, const char *enseignant_id);

/* Enseignant operations (enseignant.c) */
int enseignant_record_note(const char *etudiant_id, const char *module_id, double valeur);
int enseignant_record_absence(const char *etudiant_id, const char *module_id,
                              const char *date, int duree_heures, int justifiee);
void enseignant_format_students(const char *enseignant_id, char *out_buf, size_t buf_size);
int enseignant_list_notes(const char *enseignant_id, TeacherNoteRecord records[], int capacity);
int enseignant_list_absences(const char *enseignant_id, TeacherAbsenceRecord records[], int capacity);
int enseignant_update_note(int record_index, const char *etudiant_id,
                           const char *module_id, double valeur);
int enseignant_update_absence(int record_index, const char *etudiant_id,
                              const char *module_id, const char *expected_date,
                              const char *new_date, int duree_heures, int justifiee);

/* Etudiant operations (etudiant.c) */
void etudiant_format_summary(const char *etudiant_id, char *out_buf, size_t buf_size);
void etudiant_format_recommendations(const char *etudiant_id, char *out_buf, size_t buf_size);

#endif
