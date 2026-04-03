#include <stdio.h>
#include <string.h>

int main(void){
    int n_routes, n_transitions, i, j, k, m, pass, coincidence;

    // Obtener rutas
    scanf("%d", &n_routes);
    getchar();

    char routes[n_routes][2][100];

    for (i = 0; i < n_routes; i++){
        fgets(routes[i][0], sizeof(routes[i][0]), stdin);
        routes[i][0][strcspn(routes[i][0], "\n")] = '\0';

        char *separator = strchr(routes[i][0], ' ');
        if (!separator) {
            printf("Formato inválido\n");
            return 1;
        }
        *separator = '\0';

        strcpy(routes[i][1], separator + 1);
        separator = strchr(routes[i][1], ' ');
        if (separator){
            *separator = '\0';
        }
    }

    // Obtener transiciones
    scanf("%d", &n_transitions);
    getchar();

    char transitions[n_transitions][100];

    for (i = 0; i < n_transitions; i++){
        fgets(transitions[i], sizeof(transitions[i]), stdin);
        transitions[i][strcspn(transitions[i], "\n")] = '\0';
    }

    // Operación de traducción entre rutas y translaciones
    char translations[n_transitions][100];
    char *first_ptr, *scnd_ptr;

    for (i = 0; i < n_transitions; i++){
        coincidence = -1;

        for (pass = 0; pass < 2 && coincidence == -1; pass++){
            for (j = 0; j < n_routes; j++){
                char curr_transition[100], curr_route[100], params[10][100];
                k = 0;

                strcpy(curr_route, routes[j][0]);
                strcpy(curr_transition, transitions[i]);

                char* routes_tok = strtok_r(curr_route, "/", &first_ptr);
                char* transition_tok = strtok_r(curr_transition, "/", &scnd_ptr);

                if ((routes_tok == NULL) && (transition_tok == NULL)) {
                    strcpy(translations[i], routes[j][1]);
                    coincidence = 1;
                    break;
                }

                while ((routes_tok != NULL) && (transition_tok != NULL)){
                    if (strchr(routes_tok, ':') == NULL){
                        if ((strcmp(routes_tok, transition_tok) != 0)){
                            coincidence = -1;
                            break;
                        }
                    } else {
                        strcpy(params[k], transition_tok);
                        k++;
                    }

                    routes_tok = strtok_r(NULL, "/", &first_ptr);
                    transition_tok = strtok_r(NULL, "/", &scnd_ptr);
                }

                if ((routes_tok == NULL) && (transition_tok == NULL)) {
                    coincidence = 1;
                }

                if (coincidence == 1){
                    if (pass == 0 && k > 0){
                        coincidence = -1;
                        continue;
                    }
                    strcpy(translations[i], routes[j][1]);
                    for (m = 0; m < k; m++){
                        strcat(translations[i], " ");
                        strcat(translations[i], params[m]);
                    }
                    break;
                }
            }

            if (coincidence == -1){
                strcpy(translations[i], "404 Not Found");
            }
        }

    }

    // Impresión de resultados
    for (i = 0; i < n_transitions; i++){
        printf("%s\n", translations[i]);
    }

    return 0;
}
