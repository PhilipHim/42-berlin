#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>

// ANSI Farb-Codes für Terminal-Ausgabe
#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

// Hilfsfunktion: Erstellt automatisch Testdateien im Ordner
void create_test_file(const char *filename, const char *content)
{
	int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd != -1)
	{
		write(fd, content, strlen(content));
		close(fd);
	}
}

// Hilfsfunktion: Führt das GNL auf der Datei aus und validiert das Verhalten
void run_test(const char *test_name, const char *filename)
{
	printf(BLUE "--- Test: %s ---\n" RESET, test_name);
	int fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		printf(RED "Fehler: Konnte Testdatei %s nicht öffnen\n" RESET, filename);
		return;
	}

	char *line;
	int line_num = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		// Zeige die gelesene Zeile an. [ und ] markieren den genauen Start und das Ende
		printf("Zeile %d: [%s", line_num++, line);
		
		// Prüfen, ob am Ende ein Newline steht, um die Klammer richtig zu setzen
		if (line[0] != '\0' && line[strlen(line) - 1] == '\n')
			printf("]\n");
		else
			printf(YELLOW "<-- Kein \\n am Ende!" RESET "]\n");
		
		free(line);
	}
	close(fd);

	// CRITICAL EDGE CASE: Was passiert, wenn man nach EOF (End of File) nochmal aufruft?
	line = get_next_line(fd);
	if (line == NULL)
		printf(GREEN "✓ Nach EOF korrekt NULL zurückgegeben.\n" RESET);
	else
	{
		printf(RED "✗ FEHLER: GNL nach EOF hat Speicher zurückgegeben statt NULL!\n" RESET);
		free(line);
	}
	printf("\n");
}

int	main(void)
{
	printf(CYAN "=========================================\n");
	printf("   STARTING HARDCORE GET_NEXT_LINE TEST  \n");
	printf("=========================================\n\n" RESET);

	// TEST 1: Standard-Text mit unregelmäßigen Zeilen
	create_test_file("t_normal.txt", "Hallo Welt\nDies ist die zweite Zeile\nKurz\nLetzte Zeile ohne Newline");
	run_test("Standard-Text (Letzte Zeile ohne \\n)", "t_normal.txt");

	// TEST 2: Eine komplett leere Datei (Gern genommenes Tool der Moulinette zum Crashen)
	create_test_file("t_empty.txt", "");
	run_test("Komplett leere Datei", "t_empty.txt");

	// TEST 3: Nur Zeilenumbrüche
	create_test_file("t_newlines.txt", "\n\n\n");
	run_test("Datei enthält nur Zeilenumbrüche (\\n\\n\\n)", "t_newlines.txt");

	// TEST 4: Eine extrem lange Zeile (Zwingt deinen Buffer/Stash in die Knie)
	char giant_line[2005];
	memset(giant_line, 'A', 2000); // 2000-mal der Buchstabe 'A'
	giant_line[2000] = '\n';
	giant_line[2001] = 'B'; // Eine zweite kurze Zeile dahinter
	giant_line[2002] = '\n';
	giant_line[2003] = '\0';
	create_test_file("t_giant.txt", giant_line);
	run_test("Überdimensionierte Zeile (2000 Zeichen)", "t_giant.txt");

	// TEST 5: Ungültige File Descriptoren (Muss sofort NULL zurückgeben, ohne zu crashen!)
	printf(BLUE "--- Test: Fiese File Descriptoren (Fds) ---\n" RESET);
	
	char *invalid_line = get_next_line(-1);
	if (invalid_line == NULL)
		printf(GREEN "✓ Negativer FD (-1) fängt dein Code korrekt ab.\n" RESET);
	else
	{
		printf(RED "✗ FEHLER: GNL mit FD -1 hat nicht NULL zurückgegeben!\n" RESET);
		free(invalid_line);
	}

	invalid_line = get_next_line(4242);
	if (invalid_line == NULL)
		printf(GREEN "✓ Ungeöffneter Riesen-FD (4242) fängt dein Code korrekt ab.\n" RESET);
	else
	{
		printf(RED "✗ FEHLER: GNL mit FD 4242 hat nicht NULL zurückgegeben!\n" RESET);
		free(invalid_line);
	}

	printf("\n" CYAN "=========================================\n");
	printf("             TESTS BEENDET               \n");
	printf("=========================================\n" RESET);

	// Falls du auf einem Mac an der Schule bist, entkommentiere die nächste Zeile für automatischen Leak-Check:
	// system("leaks gnl");

	return (0);
}