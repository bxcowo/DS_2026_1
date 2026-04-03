#include <stdio.h>

int main(void){
    int i, j, mejor_cliente, curr_max_counter, curr_min, curr_socio, curr_terminal, curr_cliente, num_socios, num_terminales, num_transaciones;

    scanf("%d%d%d", &num_socios, &num_terminales, &num_transaciones);

    if (num_socios < 1){
        printf("Escribir un número de socios válida: %d tiene que ser mayor a 1\n", num_socios);
        return 1;
    }

    if (num_transaciones > 1000){
        printf("Escribir número de transacciones válida: %d tiene que ser menor a 1000\n", num_transaciones);
        return 1;
    }

    int id_socio_terminal[num_terminales][2], id_socio_cliente[num_transaciones][2], lista_fidelidad[num_socios][2];

    for (i = 0; i < num_terminales; i++){
        scanf("%d%d", &id_socio_terminal[i][0], &id_socio_terminal[i][1]);

        if ((id_socio_terminal[i][0] < 1) || (id_socio_terminal[i][0] > num_socios) ){
            printf("Escribir ID de socio válido: %d tiene que ser mayor a 1 y menor al número de socios\n", id_socio_terminal[i][0]);
            return 1;
        }

        if ((id_socio_terminal[i][1] < 1) || (id_socio_terminal[i][0] > 10000) ){
            printf("Escribir ID de terminal válido: %d tiene que ser mayor a 1 y menor a 10000\n", id_socio_terminal[i][1]);
            return 1;
        }
    }

    for (i = 0; i < num_transaciones; i++){
        scanf("%d%d", &curr_cliente, &curr_terminal);

        if ((curr_cliente < 1) || (curr_cliente > 100000)){
            printf("Escribir ID de cliente válido: %d tiene que ser mayor a 1 y menor a 100000\n", curr_cliente);
            return 1;
        }

        if ((curr_terminal < 1) || (curr_terminal > 10000)){
            printf("Escribir ID de terminal válido: %d tiene que ser mayor a 1 y menor a 10000\n", curr_terminal);
            return 1;
        }

        for (j = 0; j < num_terminales; j++){
            if (id_socio_terminal[j][1] == curr_terminal) {
                break;
            }
        }

        if (j == num_terminales){
            printf("Ingrese un ID de terminal ya registrado.\n");
            return 1;
        }

        id_socio_cliente[i][0] = id_socio_terminal[j][0];
        id_socio_cliente[i][1] = curr_cliente;
    }

    // Inicializamos valores de fidelidad
    for (i = 0; i < num_socios; i++){
        lista_fidelidad[i][0] = i+1;
        lista_fidelidad[i][1] = -1;
    }

    // Ordenamos los registros socio y cliente
    for (i = 0; i < num_transaciones - 1; i++){
        curr_min = i;
        for (j = i + 1; j < num_transaciones; j++){
            if (id_socio_cliente[curr_min][0] > id_socio_cliente[j][0]){
                curr_min = j;
            } else if (id_socio_cliente[curr_min][0] == id_socio_cliente[j][0]){
                if (id_socio_cliente[curr_min][1] > id_socio_cliente[j][1]){
                    curr_min = j;
                }
            }
        }
        curr_socio = id_socio_cliente[curr_min][0];
        curr_cliente = id_socio_cliente[curr_min][1];
        id_socio_cliente[curr_min][0] = id_socio_cliente[i][0];
        id_socio_cliente[curr_min][1] = id_socio_cliente[i][1];
        id_socio_cliente[i][0] = curr_socio;
        id_socio_cliente[i][1] = curr_cliente;
    }

    // Obtenemos lista de fidelidad
    curr_socio = id_socio_cliente[0][0];
    curr_cliente = id_socio_cliente[0][1];
    mejor_cliente = id_socio_cliente[0][1];
    j = 1;
    curr_max_counter = 1;
    for (i = 1; i < num_transaciones; i++){
        if (curr_socio != id_socio_cliente[i][0]){
            if (curr_max_counter < j){
                mejor_cliente = curr_cliente;
            }
            lista_fidelidad[curr_socio - 1][1] = mejor_cliente;
            j = 1;
            curr_max_counter = 1;
            curr_socio = id_socio_cliente[i][0];
            curr_cliente = id_socio_cliente[i][1];
            mejor_cliente = id_socio_cliente[i][1];

        } else {
            if (curr_cliente == id_socio_cliente[i][1]){
                j++;
            } else {
                if (curr_max_counter < j){
                    mejor_cliente = curr_cliente;
                    curr_max_counter = j;
                }
                j = 1;
                curr_cliente = id_socio_cliente[i][1];
            }
        }
    }

    if (curr_max_counter < j){
        mejor_cliente = curr_cliente;
    }
    lista_fidelidad[curr_socio - 1][1] = mejor_cliente;

    for (i = 0; i < num_socios; i++){
        printf("%d %d\n", lista_fidelidad[i][0], lista_fidelidad[i][1]);
    }

    return 0;
}
