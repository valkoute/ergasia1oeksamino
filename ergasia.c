#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
    printf("Welcome to the Battleship vs Computer\n"); // καλωσορίζει τον παίκτη στο παιχνίδι
    char board[10][10], direction, name[15], placementsure;
    int age, i, j, shiptype = 0, row, col, fitshorizontally = 1, fitsvertically = 1, numofplacedships = 0;
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            board[i][j] = '.';
        }
    }
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    do
    {
        printf("Please enter your name and age:\n");
        scanf("%14s %d", name, &age); // Ζητάει από τον παίκτη να εισάγει το όνομά του και την ηλικία του
        if (age >= 120 || age <= 0)
        {
            printf("Invalid age. Please enter a valid age between 1 and 120:\n");
            scanf("%d", &age); // Ξαναζητάει την ηλικία του παίκτη αν αυτή που έχει εισάγει δεν είναι έγκυρη
        }
    } while (age > 120 || age <= 0);
    printf("%s %d\n", name, age);
    do
    {
        // Βάζει δύο πλοία στον πίνακα του παίκτη, ενώ αν ο παίκτης δεν αρέσκεται από την τοποθέτηση τους επαναλαμβάνεται η διαδικασία
        numofplacedships = 0;
        while (numofplacedships < 2)
        {
            if (shiptype == 0)
            {
                printf("To place the 2 cell ship type 1 and to place the 4 cell ship type 2\n");
                scanf("%d", &shiptype); // Ζητάει από τον παίκτη να επιλέξει τον τύπο του πλοίου που θέλει να τοποθετήσει
                while (shiptype != 1 && shiptype != 2)
                { // όσο ο τύπος πλοίου που έχει επιλέξει ο παίκτης δεν είναι 1 ή 2 συνεχίζει να ζητάει να επαναεισάγει τον τύπο πλοίου
                    printf("Invalid ship type. Please enter 1 or 2.\n");
                    scanf("%d", &shiptype);
                }
            }
            else if (shiptype == 1)
            {
                shiptype = 2;
            }
            else
            {
                shiptype = 1;
            }

            // Η τοποθέτηση πλοίων επαναλαμβάνεται ώσπου να μην τοποθετούνται πλοία το ένα πάνω στο άλλο και να χωράνε στον πίνακα
            int placed = 0;
            while (!placed)
            {
                fitshorizontally = 1;
                fitsvertically = 1;
                printf("Type the coordinates where you want to place your ship (row and column):\n");
                if (scanf("%d %d", &row, &col) != 2)
                {
                    row = -1;
                    col = -1;
                }
                while (row < 0 || row > 9 || col < 0 || col > 9)
                { // όσο οι συντεταγμένες που έχει εισάγει ο παίκτης είναι εκτός ορίων συνεχίζει να ζητάει να επαναεισάγει τις συντεταγμένες
                    printf("Out of bounds\n");
                    scanf("%d %d", &row, &col);
                }
                // Έλεγχος αν ολόκλητο το πλοίο χωράει στον πίνακα, είτε οριζόντια έιτε κάθετα ανάλογα με το μέγεθός του και δίνει τιμή 0 αν δεν χωράει
                if (shiptype == 1)
                {
                    if (col + 1 > 9)
                    {
                        fitshorizontally = 0;
                    }
                    if (row + 1 > 9)
                    {
                        fitsvertically = 0;
                    }
                }
                else if (shiptype == 2)
                {
                    if (col + 3 > 9)
                    {
                        fitshorizontally = 0;
                    }
                    if (row + 3 > 9)
                    {
                        fitsvertically = 0;
                    }
                }

                int overlap = 0;                      // μεταβλητή ελέγχου ώστε να μην τοποθετούνται πλοία το ένα πάνω στο άλλο
                int length = (shiptype == 1) ? 2 : 4; // μήκος πλοίου ανάλογα με τον τύπο του

                if (fitshorizontally == 1 && fitsvertically == 1)
                {
                    printf("Place the ship Horizontally (H,h) or Vertically (V,v)? ");
                    scanf(" %c", &direction);
                    while (direction != 'H' && direction != 'h' && direction != 'V' && direction != 'v') // όσο η κατεύθυνση που έχει επιλέξει ο παίκτης δεν είναι έγκυρη συνεχίζει να ζητάει να επαναεισάγει την κατεύθυνση
                    {
                        printf("\nInvalid direction. Please enter H/h or V/v.\n");
                        scanf(" %c", &direction);
                    }

                    // ελέγχει αν το πλοίο που θέλει να τοποθετήσει ο παίκτης επικαλύπτει κάποιο άλλο πλοίο
                    if (direction == 'H' || direction == 'h')
                    {
                        for (int k = 0; k < length; k++)
                        {
                            if (board[row][col + k] == '#')
                            {
                                overlap = 1;
                                break;
                            }
                        }
                    }
                    else // εδώ με την else ελέγχει αν με την κάθετη τοποθέτηση, αφού οι τιμές έχουν ελεγχθεί πάνω ήδη οπότε αναγκαστικά αν δεν είναι h είναι v, πέφτουν πλόια το ένα πάνω στο άλλο
                    {
                        for (int k = 0; k < length; k++)
                        {
                            if (board[row + k][col] == '#')
                            {
                                overlap = 1;
                                break;
                            }
                        }
                    }

                    if (overlap)
                    {
                        printf("can't put the ship above the other\n");
                        continue; // αν γίνει τοποθέτηση ενός πάνω στο άλλο πλοίο ξαναζητάει συντεταγμένες
                    }

                    // Τοποθέτηησ πλοίου αναλόγως του μήκους του στον πίνακα
                    if (direction == 'H' || direction == 'h')
                    {
                        for (int k = 0; k < length; k++)
                            board[row][col + k] = '#';
                    }
                    else
                    {
                        for (int k = 0; k < length; k++)
                            board[row + k][col] = '#';
                    }
                    placed = 1;
                    numofplacedships += 1;
                }
                else if (fitshorizontally == 0 && fitsvertically == 1)
                {
                    // Αν δεν μπορεί να τοποθετηθεί οριζόντια, αναγκαστική κάθετη τοποθέτηση, έλεγχος για "τρακάρισμα", δεν έρχεται οδική στη θάλασσα
                    for (int k = 0; k < length; k++)
                    {
                        if (board[row + k][col] == '#')
                        {
                            overlap = 1;
                            break;
                        }
                    }
                    if (overlap)
                    {
                        printf("can't put the ship above the other\n");
                        continue;
                    }
                    printf("\nShip does not fit horizontally, placing vertically.\n");
                    for (int k = 0; k < length; k++)
                        board[row + k][col] = '#';
                    placed = 1;
                    numofplacedships += 1;
                }
                else if (fitshorizontally == 1 && fitsvertically == 0)
                {
                    // Παρόμοιος έλεγχος απλά για την οριζόντια τοποθέτηση
                    for (int k = 0; k < length; k++)
                    {
                        if (board[row][col + k] == '#')
                        {
                            overlap = 1;
                            break;
                        }
                    }
                    if (overlap)
                    {
                        printf("can't put the ship above the other\n");
                        continue;
                    }
                    printf("\nShip does not fit vertically, placing horizontally.\n");
                    for (int k = 0; k < length; k++)
                        board[row][col + k] = '#';
                    placed = 1;
                    numofplacedships += 1;
                }
                else
                {
                    printf("\nShip does not fit in either direction. Please choose different coordinates.\n");
                    continue;
                }
            } // Τέλος της while αν δεν έχει τοποθετηθεί το πλοίο
        }
        do
        {
            for (i = 0; i < 10; i++)
            {
                for (j = 0; j < 10; j++)
                {
                    printf("%c ", board[i][j]);
                }
                printf("\n");
            }
            printf("\nDo you accept this placement? (y/n)\n");
            scanf("%c", &placementsure);
        } while (placementsure != 'y' && placementsure != 'Y' && placementsure != 'n' && placementsure != 'N'); // έλεγχος τιμής για την επιβεβαίωση του πίνακα
        if (placementsure == 'n' || placementsure == 'N')
        {
            numofplacedships = 0;
            for (i = 0; i < 10; i++)
            {
                for (j = 0; j < 10; j++)
                {
                    board[i][j] = '.'; // αν δεν αρέσει η τοποθέτηση στον παίκτη τότε μηδενίζει τον πίνακα και ξαναρχίζουμε
                }
            }
        }
    } while (placementsure == 'n' || placementsure == 'N');
    // αφού έχουν τοποθετηθεί τα πλοία του παίκτη, τοποθετούνται τυχαία τα πλοία του υπολογιστή
    char comp_board[10][10];
    char shots_board[10][10];
    int comp_tried[10][10];
    int player_hits = 0, comp_hits = 0;
    int total_ship_cells = 6; // το συνολικό μέγεθος των πλοίων του υπολογιστή (2+4)

    // δημιουργία και αρχικοποίηση των πινάκων του υπολογιστή
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            comp_board[i][j] = '.';
            shots_board[i][j] = '.'; // η όψη του πίνακα των βολών ώστε να μην φαίνονται τα πλοία του υπολογιστή και του παίκτη
            comp_tried[i][j] = 0;    // πίνακας όπου ξέρει ο υπολογιστής αν έχει ρίξει στο τυχαίο κελί ανάλογα με την τιμή στο κελί του πίνακα(0 ή 1)
        }
    }
    int comp_remaining = 100; // αριθμός μη δοκιμασμένων κελιών από τον υπολογιστή

    // δίνεται μια τυχαία τιμή
    srand((unsigned int)time(NULL));

    // τοποθετούνται δύο πλοία τυχαία με έλεγχο αν επικαλύπτονται
    int ship_lengths[2] = {2, 4};
    for (int s = 0; s < 2; s++)
    {
        int len = ship_lengths[s];
        int placed = 0;
        while (!placed)
        {
            int r = rand() % 10;
            int c = rand() % 10;
            int horiz = rand() % 2; // τυχαία επιλογή οριζόντιας ή κάθετης τοποθέτησης, αν είναι 0 κάθετη, αν είναι 1 οριζόντια
            // έλεγχος των ορίων του πίνακα και αν επικαλύπτονται πλοία
            if (horiz)
            {
                if (c + len - 1 > 9)
                    continue;
                int overlap = 0;
                for (int k = 0; k < len; k++)
                    if (comp_board[r][c + k] == '#')
                    {
                        overlap = 1;
                        break;
                    }
                if (overlap)
                    continue;
                for (int k = 0; k < len; k++)
                    comp_board[r][c + k] = '#';
                placed = 1;
            }
            else
            {
                if (r + len - 1 > 9)
                    continue;
                int overlap = 0;
                for (int k = 0; k < len; k++)
                    if (comp_board[r + k][c] == '#')
                    {
                        overlap = 1;
                        break;
                    }
                if (overlap)
                    continue;
                for (int k = 0; k < len; k++)
                    comp_board[r + k][c] = '#';
                placed = 1;
            }
        }
    }
    int game_over = 0, player_total_cells = 6; // δήλωση τιμής σε περίπτωση νίκης και των αριθμό κελιών των πλοίων του παίκτη
    while (!game_over)
    {
        // σειρά του παίκτη, συνεχίζει να ρίχνει αν χτυπάει πλοίο
        int player_turn = 1;
        while (player_turn && !game_over)
        {
            printf("\nEnter row and column to fire: ");
            if (scanf("%d %d", &row, &col) != 2)
            {
                // σε περίπτωση λάθους εισόδου καθαρίζει το buffer
                int ch;
                while ((ch = getchar()) != '\n')
                    ;
                printf("Out of bounds\n");
                continue;
            }
            if (row < 0 || row > 9 || col < 0 || col > 9) // έλεγχος αν οι συντεταγμένες είναι εντός ορίων
            {
                printf("Out of bounds\n");
                continue;
            }
            if (shots_board[row][col] == '@' || shots_board[row][col] == 'X') // έλεγχος αν έχει
            {
                printf("Position already tried\n");
                continue;
            }
            if (comp_board[row][col] == '#') // αν χτυπήσει πλοίο γράφει hit και βάζει στον πίνακα των βολών την τιμή '@'
            {
                printf("Hit!\n");
                shots_board[row][col] = '@';
                player_hits++; // αύξηση των χτυπημένων κελιών του παίκτη
                // έλεγχος νίκης
                if (player_hits >= total_ship_cells) // αν τα χτυπήματα είναι 6, δηλαδή ίσα με τα κελια των πλοίων τότε νικάει ο παίκτης και τελειώνει το παιχνίδι
                {
                    printf("Player won\n");
                    game_over = 1;
                    break;
                }
                // αν χτυπήσει πλοίο ο παίκτης συνεχίζει να παίζει
                // δείχνει τον πίνακα των βολών
                printf("Your shots board:\n");
                for (i = 0; i < 10; i++)
                {
                    for (j = 0; j < 10; j++)
                        printf("%c ", shots_board[i][j]);
                    printf("\n");
                }
            }
            else // πείπτωση αστοχίας βολής
            {
                printf("Miss.\n");
                shots_board[row][col] = 'X';
                player_turn = 0; // χάνει την σειρά του ο παίκτης και παίζει ο υπολογιστής
                // δείχνει τον πίνακα των βολών
                printf("Your shots board:\n");
                for (i = 0; i < 10; i++)
                {
                    for (j = 0; j < 10; j++)
                        printf("%c ", shots_board[i][j]);
                    printf("\n");
                }
            }
        } // τέλος της σειράς του παίχτη

        if (game_over)
            break;

        // σειρά του υπολογιστή, διαλέγει τυχαία θέση που δεν έχει δοκιμάσει ακόμα, συνεχίζει αν χτυπήσει
        int comp_turn = 1;
        while (comp_turn && !game_over)
        {
            if (comp_remaining <= 0) // αν έχουν δοκιμαστεί όλα τα κελιά τελειώνει η σειρά του υπολογιστή
            {
                comp_turn = 0;
                break;
            }
            int cr, cc;
            do
            {
                cr = rand() % 10;
                cc = rand() % 10;
            } while (comp_tried[cr][cc]); // διαλέγει τυχαία ένα κελί μέχρι να βρει ένα που δεν έχει δοκιμάσει ακόμα
            comp_tried[cr][cc] = 1;
            comp_remaining--;
            printf("Computer fires at %d %d\n", cr, cc);
            if (board[cr][cc] == '#')
            {
                printf("Computer hit your ship!\n");
                board[cr][cc] = '@'; // δηλώνει χτύπημα στον πίνακα του παίκτη
                comp_hits++;
                if (comp_hits >= player_total_cells)
                {
                    printf("Computer won\n");
                    game_over = 1;
                    break;
                }
                // αν χτυπήσει παίζει ξανά ο υπολογιστής
            }
            else
            {
                printf("Computer missed.\n");
                board[cr][cc] = (board[cr][cc] == '.') ? 'X' : board[cr][cc];
                comp_turn = 0; /* back to player */
            }
        } // αν αστοχήσει ο υπολογιστής τελειώνει η σειρά του
    } // τέλος της επανάληψης του παιχνιδιού
    // για τυχών διευκρινήσεις στείλτε μου μήνυμα. Συντάκτης κώδικα Βαλεντίνος Κουτεκίδης, ict25160, email:valkoute@ihu.gr

    return 0;
}