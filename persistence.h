#ifndef PERSISTENCE_H
#define PERSISTENCE_H

int saveDatabase(const char *filename);
int loadDatabase(const char *filename);

int importStudentsFromCSV(const char *filename);
int exportStudentsToCSV(const char *filename);

int databaseHasUnsavedChanges(void);
void markDatabaseAsSaved(void);
void markDatabaseAsChanged(void);

#endif
