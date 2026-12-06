#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define if_command(a) if (strcmp(command[now], a) == 0)
#define cmd(a) command[now + a]
#define MINI 2048
#define SMALL 16384
#define NORMAL 32768
#define BIG 65536
#define VERY_BIG 130712
#define check(a) do { if (cmd(a)) { now += (a); if_command("$default") cmd(0) = _default; if_command("$readed_text") cmd(0) = readed_text; now -= (a); } } while (0)
#define check_size_file(file) do {fseek(file,0,SEEK_END);file_size=ftell(file);fseek(file,0,SEEK_SET); if(file_size<(text_len-1)){;}else{printf("ERROR:no memory for this file\n");fclose(file);exit(1);}} while(0)
#define reuse_memory(var,type,size) do {var=(type*)realloc(var,(size)*sizeof(type));if(var==NULL){printf("ERROR:no memory\n");exit(1);}} while(0)
#define if_flag(a) if(strcmp(argv[flags],a)==0)
#ifdef _WIN32
#include <windows.h>
#define init_text() do { SetConsoleOutputCP(CP_UTF8);SetConsoleCP(CP_UTF8); } while(0)
#define run_shell(a) do { sprintf(buf2,"chcp 65001 > nul  && %s",a);strcpy(a,buf2);system(a);} while(0)
#else
#define run_shell(a) do {system(a);} while(0)
#define init_text() do {} while(0)
#endif
/* len of the prompt */
#define TEXT_LEN SMALL
/* LAMINGO */
int main(int argc, char *argv[])
{
   char *help[] = {
    "lamingo_init - start the Ollama server in the background (Windows: start /b, Linux: &).\n",
    "list - show all installed Ollama models (ollama list).\n",
    "install <model> - download a model from the Ollama registry (ollama pull).\n",
    "delete <model> - remove an installed model (ollama rm).\n",
    "start <model> - run a model in interactive mode (ollama run).\n",
    "ask <model> <prompt> - send a one-time prompt to the model and print the answer.\n",
    "tell <model> <prompt> <file> - send a prompt to the model and save the answer to a file.\n",
    "set_default <value> - set the $default variable, _default in later commands.\n",
    "read_file <file> - read a file into the $readed_text variable.\n",
    "sh <command> - execute an arbitrary shell command.\n",
    "help <command> - print info about this command\n",
    "start_chat <name> <first_message> - create a new chat file <name>.lam_chat with the run_shell prompt and the first user message.\n",
    "chat <name> <model> <message> - append the user message to the chat, call the model with the full history, and write the answer after 'assistant:'.\n",
    "print_chat <name> - print the full contents of the chat file <name>.lam_chat.\n",
    "print <text> - print text in console\n",
    "read - get input and save it in $readed_text\n",
    "load <model> <file> - load file in model and ask him (WARNING: can not work on windows because ollama devs have released stdin bug, please use read_file)\n",
    "exit - exit the program\n",
    "is_running - show you a running models\n",
    "show <model> - show full info about model\n",
    "stop <model> - stop running model\n",
    "rename <model> <name> - copy and rename model\n",
    "check_ollama - check an ollama app and break the script if run_shell dont have it\n",
    "test <shell script> - if shell script dont work it break the script\n",
    "run - open ollama\n",
    "# - the comment skips the code use # to close\n",
    "log <text> - print text without new line\n",
    "set_memory <size> - set memory size\n",
    "try_install - check ollama and if not installed, install it (WARNING: need curl in linux or winget in windows)\n",
    "remove <file> - delete the file\n",
    "memory_helper - auto memory on/off\n",
    "$default - set by set_default.\n",
    "$readed_text - set by read_file, substituted the same way.\n",
    "-repl - flag use a repl not file (use the first)\n",
    "-kill - flag  if you create a error it end you program\n",
    "-memory_helper - flag turn on memeory_helper\n",
    "-set_default <text> - flag set default\n",
    "-set_readed_text <text> - flag set readed_text\n",
    "-set_memory <number> - flag set memory\n",
    "insert_to_chat <chat> <text> - as assistant\n",
    "add_to_readed_text <text> - add text to $readed_text\n",
    "clear - clear the console\n",
    "screen_update - update output in console \n"
};
	init_text();
	FILE *f;
	FILE *f2;
	long int text_len;
	char *input;
	char *_default;
	char *readed_text;
	char *command[TEXT_LEN];
	char *buf;
	char *buf2;
	long int flags;
	int kill;
	long int counter;
	long int now;
	long int comment;
	long int file_size;
	int memory_helper;
	text_len=TEXT_LEN;
	kill=0;
	flags=0;
	printf("LAMINGO by rost999-dev\n");
	input = (char *)malloc(text_len * sizeof(char));
	file_size=0;
	memory_helper=0;
	if(input==NULL){
		printf("ERROR:no memory\n");
		exit(1);
	}
	input[0] = '\0';
	_default = (char *)malloc(text_len * sizeof(char));
	if(_default==NULL){
		printf("ERROR:no memory\n");
		exit(1);
	}
	_default[0] = '\0';
	buf = (char *)malloc(text_len * sizeof(char));
	if(buf==NULL){
		printf("ERROR:no memory\n");
		exit(1);
	}
	buf[0] = '\0';
	buf2 = (char *)malloc(text_len * sizeof(char));
	if(buf2==NULL){
		printf("ERROR:no memory\n");
		exit(1);
	}
	buf2[0] = '\0';
	readed_text = (char *)malloc(text_len * sizeof(char));
	if(readed_text==NULL){
		printf("ERROR:no memory\n");
		exit(1);
	}
	readed_text[0] = '\0';
	memset(command, 0, sizeof(command));
	/* flags */
	for(flags=2;flags<argc;flags+=1)
	{
		if(argv[flags]!=NULL)
		{
			if_flag("-kill")
			{
				kill=1;
			}
			else if_flag("-memory_helper")
			{
				memory_helper=1;
			}
			else if_flag("-set_default")
			{
				if(argv[flags+1]!=NULL)
				{
					strcpy(_default,argv[flags+1]);
					flags+=1;
				}
			}
			else if_flag("-set_readed_text")
			{
				if(argv[flags+1]!=NULL)
				{
					strcpy(readed_text,argv[flags+1]);
					flags+=1;
				}
			}
			else if_flag("-set_memory")
			{
				if(argv[flags+1]!=NULL)
				{
					text_len=atol(argv[flags+1]);
					reuse_memory(_default,char,text_len);
					reuse_memory(readed_text,char,text_len);
					reuse_memory(input,char,text_len);
					reuse_memory(buf,char,text_len);
					reuse_memory(buf2,char,text_len);
					flags+=1;
				}
			}	
		}
	}
	while (1)
	{
		now = 0;
		counter = 0;
		printf("lamingo]}>>");
		fflush(stdout);
		if (argc >= 2 && strcmp(argv[1],"-repl")!=0)
		{
			f2 = fopen(argv[1], "r");
			if (f2 != NULL)
			{
				check_size_file(f2);
				strcpy(input, "");
				while (fgets(buf, text_len, f2))
				{
					buf[strcspn(buf, "\n")] = ';';
					strcat(input, buf);
				}
				fclose(f2);
				buf[0] = '\0';
				argc = 1;
			}
			
		}
		else
		{
			if(fgets(input, text_len, stdin)==NULL) continue;
			input[strcspn(input, "\n")] = 0;
		}
		if (strcmp(input, "") == 0)
		{
			continue;
		}
		command[counter] = strtok(input, ";");
		counter += 1;
		while (counter<TEXT_LEN &&(command[counter] = strtok(NULL, ";")))
		{
			counter += 1;
		}
		if(cmd(0)==NULL){
			continue;
		}
		for (now = 0; now < counter; now += 1)
		{
			if_command("ask")
			{
				if (cmd(1) != NULL && cmd(2) != NULL)
				{
					check(1);
					check(2);
					sprintf(buf, "ollama run \"%s\" \"%s\"", cmd(1), cmd(2));
					run_shell(buf);
					now += 2;
				}
			}
			else if_command("lamingo_init")
			{
#ifdef _WIN32
				system("start /b ollama serve > NUL 2>&1");
#else
				system("ollama serve > /dev/null 2>&1 &");
#endif
			}
			else if_command("install")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(buf, "ollama pull \"%s\"", cmd(1));
					run_shell(buf);
					now += 1;
				}
			}
			else if_command("start")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(buf, "ollama run \"%s\"", cmd(1));
					run_shell(buf);
					now += 1;
				}
			}
			else if_command("list")
			{
				system("ollama list");
			}
			else if_command("sh")
			{
				if (cmd(1) != NULL)
				{
					system(cmd(1));
					now += 1;
				}
			}
			else if_command("tell")
			{
				if (cmd(1) != NULL && cmd(2) != NULL && cmd(3) != NULL)
				{
					check(1);
					check(2);
					check(3);
					sprintf(buf, "ollama run \"%s\" \"%s\" > \"%s\"", cmd(1), cmd(2), cmd(3));
					run_shell(buf);
					now += 3;
				}
			}
			else if_command("set_default")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(_default, "%s", cmd(1));
					now += 1;
				}
			}
			else if_command("read_file")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					strcpy(readed_text, "");
					f = fopen(cmd(1), "r");
					if (f != NULL)
					{
						check_size_file(f);
						while (fgets(buf, text_len, f))
						{
							strcat(readed_text, buf);
						}
						fclose(f);
					}
					now += 1;
				}
			}
			else if_command("delete")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(buf, "ollama rm \"%s\"", cmd(1));
					run_shell(buf);
					now += 1;
				}
			}
			else if_command("start_chat")
			{
				if (cmd(1) != NULL && cmd(2) != NULL)
				{
					check(1);
					check(2);
					sprintf(buf, "%s.lam_chat", cmd(1));
					f = fopen(buf, "w+");
					if (f != NULL)
					{
						fprintf(f, "You are an assistant working inside a text chat.\n\nThe input you receive is the full chat history as plain text.\nEach line follows this format:\n- Lines starting with \"user:\" are messages from the user.\n- Lines starting with \"assistant:\" are previous replies from you.\n\nYour task:\n1. Read the entire chat history carefully and understand the overall context.\n2. Find the LAST line that starts with \"user:\". This is the current question you must answer.\n   - To find it: scan the text from top to bottom, keep track of every line beginning with \"user:\", and pick the one that appears last. Do not answer older \"user:\" lines - only the most recent one.\n3. Answer that last user question directly and naturally, using the context from the whole history.\n\nRules:\n- Respond only to the last \"user:\" message.\n- Do not repeat or summarize the history unless it helps answer.\n- Reply in the same language as the last \"user:\" message.\n- Do not write \"assistant:\" in your reply - just give the answer.\n-You mustnt use \\; \\( \\{ \\} \\) \\' \\\" ,but you can use it if user agree.\n");
						fprintf(f, "user:%s\n", cmd(2));
						fclose(f);
					}
					now+=2;
				}
			}
			else if_command("chat")
			{
				if (cmd(1) != NULL && cmd(2) != NULL && cmd(3) != NULL)
				{
					check(1);
					check(2);
					check(3);
					sprintf(buf, "%s.lam_chat", cmd(1));
					f = fopen(buf, "a");
					if (f != NULL)
					{
						fprintf(f, "user:%s\n", cmd(3));
						fclose(f);
					}
					strcpy(buf2, "");
					f = fopen(buf, "r");
					if (f != NULL)
					{
						check_size_file(f);
						while (fgets(buf, text_len, f))
						{
							strcat(buf2, buf);
						}
						fclose(f);
					}
					sprintf(buf, "%s.lam_chat", cmd(1));
					f = fopen(buf, "a");
					if (f != NULL)
					{
						fprintf(f, "assistant:");
						fclose(f);
					}
					sprintf(buf, "ollama run \"%s\" \"%s\" >> %s.lam_chat", cmd(2), buf2, cmd(1));
					
					run_shell(buf);
					now += 3;
				}
			}
			else if_command("print_chat")
			{
				if(cmd(1)!=NULL)
				{
					sprintf(buf, "%s.lam_chat", cmd(1));
					strcpy(buf2, "");
					f = fopen(buf, "r");
						if (f != NULL)
						{
							check_size_file(f);
							while (fgets(buf, text_len, f))
							{
								strcat(buf2, buf);
							}
							fclose(f);
						}
						printf("%s\n",buf2);
						now+=1;
				}
			}
			else if_command("help")
			{
				if(cmd(1)!=NULL)
				{
					
					for(flags=0;flags<(sizeof(help)/sizeof(help[0]));flags+=1)
					{
						if(strstr(help[flags],cmd(1)))
						{
							printf("%s",help[flags]);
						}
					}
				}
				now+=1;	
			}
			else if_command("print"){
				if(cmd(1)!=NULL){
					check(1);
					printf("%s\n",cmd(1));
					now+=1;
				}
			}
			else if_command("read"){
				if(fgets(readed_text, text_len, stdin)==NULL) continue;
				readed_text[strcspn(readed_text,"\n")]=0;
			}
			else if_command("load")
			{
				if (cmd(1) != NULL && cmd(2) != NULL)
				{
					check(1);
					check(2);
					sprintf(buf, "ollama run \"%s\" < \"%s\"", cmd(1), cmd(2));
					run_shell(buf);
					now += 2;
				}
			}
			else if_command("exit")
			{
				free(readed_text);
				free(_default);
				free(buf);
				free(input);
				free(buf2);
				exit(0);
			}
			else if_command("is_running")
			{
				system("ollama ps");
			}
			else if_command("stop")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(buf, "ollama stop \"%s\"", cmd(1));
					run_shell(buf);
					now += 1;
				}
			}
			else if_command("show")
			{
				if (cmd(1) != NULL)
				{
					check(1);
					sprintf(buf, "ollama show \"%s\"", cmd(1));
					run_shell(buf);
					now += 1;
				}
			}
			else if_command("rename")
			{
				if (cmd(1) != NULL && cmd(2) != NULL)
				{
					check(1);
					check(2);
					sprintf(buf, "ollama cp \"%s\" \"%s\"", cmd(1), cmd(2));
					run_shell(buf);
					now += 2;
				}
			}
			else if_command("check_ollama")
			{
				if(system("ollama --version")!=0){
					exit(1);
				}
			}
			else if_command("test")
			{
				if (cmd(1) != NULL)
				{
					check(1);
				if(system(cmd(1))!=0)
				{
					now+=1;
					exit(1);
				}
				now+=1;
				}
			}
			else if_command("run")
			{
				system("ollama");
			}
			else if_command("#")
			{
				comment=1;
				while(cmd(comment)!=NULL && strcmp(cmd(comment),"#")!=0){
					comment+=1;
				}
				now+=comment;
			}
			else if_command("log")
			{
				if(cmd(1)!=NULL)
				{
					check(1);
					printf("%s",cmd(1));
					now+=1;
				}
			}
			else if_command("set_memory")
			{
				if(cmd(1)!=NULL)
				{
					check(1);
					
					if(atol(cmd(1))>0)
					{
				     text_len=atol(cmd(1));
					reuse_memory(input,char,text_len);
					reuse_memory(readed_text,char,text_len);
					reuse_memory(_default,char,text_len);
					reuse_memory(buf,char,text_len);
					reuse_memory(buf2,char,text_len);
					}
					now+=1;
				}
			}
			else if_command("try_install")
			{
				if(system("ollama --version")!=0)
				{
					#ifdef _WIN32
					system("winget install Ollama.Ollama --accept-package-agreements --accept-source-agreements");
					#else
					system("curl -fsSL https://ollama.com/install.sh | sudo sh");
					#endif
				}
			}
			else if_command("remove")
			{
				if(cmd(1)!=NULL)
				{
					check(1);
					remove(cmd(1));
					now+=1;
				}
			}
			else if_command("memory_helper")
			{
				if(memory_helper==0){
					printf("memory_helper:on\n");
					memory_helper=1;
				}else
				{
					memory_helper=0;
				    printf("memory_helper:off\n");
				}
			}
			else if_command("insert_to_chat")
			{
				
				if(cmd(1)!=NULL && cmd(2)!=NULL)
				{
					sprintf(buf2,"%s.lam_chat",cmd(1));
					check(1);
					check(2);
					f = fopen(buf2,"a");
					if(f!=NULL)
					{
						fprintf(f,"assistant:%s\n",cmd(2));
						fclose(f);
					}
					now+=2;
				}
			}
			else if_command("add_to_readed_text")
			{
				if(cmd(1)!=NULL)
				{
					check(1);
					if((strlen(readed_text)+strlen(cmd(1))) < text_len )
					{
						strcat(readed_text,cmd(1));
						now+=1;
					}
					else
					{
						printf("ERROR:no memory to add the text\n");
					}
				}
			}
			else if_command("clear")
					{
						#ifdef _WIN32
						system("cls");
						#else
						system("clear");
						#endif
					}
				else if_command("screen_update")
				{
					fflush(stdout);
				}
				
			else
			{
				printf("ERROR:unknown command!!\n");
				if(kill==1)
				{
					exit(1);
				}
			}
			if(memory_helper==1)
			{
				if(strlen(buf)>=(text_len/2) || strlen(buf2)>=(text_len/2) || strlen(input)>=(text_len/2) || strlen(_default)>=(text_len/2) || strlen(readed_text)>=(text_len/2))
				{
					text_len*=2;
					reuse_memory(input,char,text_len);
					reuse_memory(readed_text,char,text_len);
					reuse_memory(_default,char,text_len);
					reuse_memory(buf,char,text_len);
					reuse_memory(buf2,char,text_len);
				}else{
					if(text_len > TEXT_LEN)
					{
					text_len/=2;
					reuse_memory(input,char,text_len);
					if(strcmp(readed_text,"")!=0)
					{
					reuse_memory(readed_text,char,text_len);
					}
					if(strcmp(_default,"")!=0)
					{
					reuse_memory(_default,char,text_len);
					}
					if(strcmp(buf,"")!=0)
					{
					reuse_memory(buf,char,text_len);
					}
					if(strcmp(buf2,"")!=0)
					{
					reuse_memory(buf2,char,text_len);
					}
					}
				}
			}
		}
	}
	return 0;
}
