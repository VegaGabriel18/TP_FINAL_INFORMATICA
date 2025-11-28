#include <stdio.h>

#include <string.h>
#include <curl/curl.h>

#include <unistd.h>

#include <time.h>


//Repositorio : https://github.com/VegaGabriel18/TP_FINAL_INFORMATICA.git

struct memory {
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp)
{
  size_t realsize = size * nmemb;
  struct memory *mem = clientp;

  char *ptr = realloc(mem->response, mem->size + realsize + 1);
  if(!ptr)
    return 0;  /* out of memory */

  mem->response = ptr;
  
  memcpy(&(mem->response[mem->size])	, data	, realsize);
  
  mem->size += realsize;
  
  mem->response[mem->size] = 0;

  return realsize;
}

void registro(const char *tipo,const char *nombre, const char *mensaje);


void reemplazar_espacios(const char *origen, char *destino, size_t dest_size)
{
	size_t j = 0;
    for (size_t i = 0; origen[i] != '\0' && j + 3 < dest_size; i++) {
        if (origen[i] == ' ') {
			
				destino[j++] = '%';
				destino[j++] = '2';
				destino[j++] = '0';
        } else {
            destino[j++] = origen[i];
        }
    }
    destino[j] = '\0';

	
	
}
	
int main(int argc, char *argv[]){
	
	if (argc < 2) {
	printf("Falta archivo token");  
    return 1;
	}
	

	
//inicializacion de curl	
	
	CURL *head = curl_easy_init();
	CURLcode res;
	if(!head)
	{
		printf("A ocurrido un error en el proceso ");
		exit(1);
		
	}
	struct memory chunk = {0};

//------------------------------------------------------------
	//APERTURA ARCHIVO TOKEN
	FILE *fp;
	char token[100] = {0};
	fp = fopen(argv[1] , "r");
	
	if (!fp) {
		printf("Error: no se pudo abrir el archivo del token.\n");
    return 1;
	}

	fgets(token, sizeof(token) , fp);
	token[strcspn(token, "\n")] = 0;
	char url[256] ;
	
	snprintf(url, sizeof(url),"https://api.telegram.org/bot%s/getUpdates", token);
//-----------------------------------------------------------	
	
//VARIABLE DE ALMACENAMIENTO
	long last_update_id = 0; 
	long long id = 0;
	char msg[300] = {0};
	char user[100];
	
	char user_encoded[100];
//-------------------------------------
	
	

	curl_easy_setopt(head , CURLOPT_URL , url);
	curl_easy_setopt(head , CURLOPT_WRITEFUNCTION , cb);
	curl_easy_setopt(head, CURLOPT_SSL_VERIFYPEER, 0L);
	curl_easy_setopt(head , CURLOPT_WRITEDATA , (void *)&chunk);
	
	
//BUCLE INFINITO	
	while(1)
	{
		
		if(last_update_id != 0)
		snprintf(url, sizeof(url),"https://api.telegram.org/bot%s/getUpdates?offset=%ld",token,last_update_id + 1);
		
		
		curl_easy_setopt(head , CURLOPT_URL , url);
		res=curl_easy_perform(head);
		
		
		if(res == CURLE_OK)
		{
			printf("Todo salio correctamente no hubo problemas el JSON GET-UPDATEES EL SIGUIENTE:\n");
			printf("--------------------------------------------------------------------\n");
			
			printf("%s", chunk.response);
			printf("\n");
			
			
		//---------------------------------------------------------------------------------------------------	
			//PARA obtener el update_id 
			char *p;
			p = strstr(chunk.response , "\"update_id\":");
			
			if(p != NULL)
			{
				sscanf(p+12 , "%ld", &last_update_id);
			}
		//---------------------------------------------------------------------------------------------------	
			//PARA OBTENER ID USUARIO y NOMBRE
						
			char *pos = strstr(chunk.response, "\"chat\":");
			if (pos != NULL) {

				// Buscar "id" dentro del bloque de chat
				char *t=strstr(pos,"\"first_name\":\"");
					
				if(t != NULL)
				{
					int a=0;			
					t = t + 14;
					while(t[a] != '"' &&  a < 255)
					{
							user[a] = t[a];
							a++;
					}
				
					user[a]=0;
				}
				
				char *id_pos = strstr(pos,"\"id\":");
				if (id_pos != NULL) {

					sscanf(id_pos + 5, "%lld", &id); 

					printf("Chat ID: %lld\n", id);

				}
				reemplazar_espacios(user, user_encoded, sizeof(user_encoded));
			}
		//---------------------------------------------------------------------------------------------------	
			//Para obtener mensaje
				
			char *msj;
			msj = strstr(chunk.response, "\"text\":\""); //"text":"
			int i=0;
				
			if(msj != NULL){
						
				msj = msj + 8;
				while(msj[i] != '"' &&  i < 255)
				{
						msg[i] = msj[i];
						i++;
				}
				
				msg[i]=0;
						
						
				printf("----------------------------------------\n");
				printf("El mensaje recibido es:%s",msg);
				printf("\n");
				printf("----------------------------------------\n");
				registro("RECIBIDO",user,msg);
				
		//---------------------------------------------------------------------------------------------------
				
				//PARA SALUDAR	
				if( strstr(msg , "hola" ) != NULL )
				{	
							snprintf(msg, sizeof(msg),"Hola-%s¿Todo%20bien", user_encoded);	
							snprintf(url, sizeof(url),"https://api.telegram.org/bot%s/sendMessage?chat_id=%lld&text=%s?",token, id, msg);
							curl_easy_setopt(head , CURLOPT_URL , url);
							
							free(chunk.response);
							chunk.response = NULL;
							chunk.size = 0;
							
							
							res=curl_easy_perform(head);
							
							if(res == CURLE_OK)
							{
							printf("MENSAJE ENVIADO CORRECTAMENTE:\n");
							printf("--------------------------------------------------------------------\n");
							
							}else{
								printf("ERROR, al enviar mensaje");
							}
							registro("ENVIADO",user,msg);
				}
				//PARA ADIOS
				if( strstr(msg , "chau" ) != NULL )
				{	
							
								
							snprintf(msg, sizeof(msg),"Adios-%s", user_encoded);
							snprintf(url, sizeof(url),"https://api.telegram.org/bot%s/sendMessage?chat_id=%lld&text=%s",token, id,msg);
							curl_easy_setopt(head , CURLOPT_URL , url);
							
							free(chunk.response);
							chunk.response = NULL;
							chunk.size = 0;
							
							
							res=curl_easy_perform(head);
							
							if(res == CURLE_OK)
							{
							printf("MENSAJE ENVIADO CORRECTAMENTE:\n");
							printf("--------------------------------------------------------------------\n");
							
							}else{
								printf("ERROR, al enviar mensaje");
							}
							registro("ENVIADO",user,msg);
				}
		//---------------------------------------------------------------------------------------------------
				//PARA HORA DE SISTEMA
				if (strstr(msg, "hora") != NULL) 
				{

					time_t t = time(NULL);
					struct tm *info = localtime(&t);

					char hora[32];
					strftime(hora, sizeof(hora), "%H:%M:%S", info);
					snprintf(url, sizeof(url),"https://api.telegram.org/bot%s/sendMessage?chat_id=%lld&text=Hora:%s",token, id, hora);

					

					curl_easy_setopt(head, CURLOPT_URL, url);

					chunk.response = NULL;
					chunk.size = 0;

					res = curl_easy_perform(head);

					if (res == CURLE_OK)
						printf("Hora enviada correctamente.\n");
						registro("ENVIADO",user,hora);
				}
				
				
					
			}

		
		}
		else{
			
			printf("ERROR_ALGO SALIO MAL, INTENTE DE NUEVO MAS TARDE");
			exit(1);
		}	
		
		
		free(chunk.response);
		chunk.response = NULL;
		chunk.size=0;
		
			
		memset(msg, 0, sizeof(msg));

		sleep(2);
	}
		
	curl_easy_cleanup(head);
	fclose(fp);

	
	
		return 0;
	
	
	
}
void registro(const char *tipo,const char *nombre, const char *mensaje)
{
    FILE *f = fopen("REGISTRO.txt", "a");
    if (!f) {
        printf("Error: no se pudo abrir REGISTRO.txt\n");
        return;
    }

    // obtener fecha/hora
    time_t t = time(NULL);
    struct tm *info = localtime(&t);
    char fh[32];
    strftime(fh, sizeof(fh), "%Y-%m-%d %H:%M:%S", info);

    fprintf(f, "[%s] %s usuario:%s -> %s\n", fh, tipo,nombre, mensaje);
    fclose(f);
}