#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
	#include <windows.h>
#endif
/* lamingo */
#define num long int
#define init(var,type,size) var=(type*)malloc(size*sizeof(type));
#define reinit(var,type,size) var=(type*)realloc(var,size*sizeof(type));if(var==NULL){printf("ERROR:no memory\n");exit(1);}
#define len 2048
#define clear_input(var) var[strcspn(var,"\n")]=0;
#define split(var,text,token,counter) var[counter]=strtok(text,token);counter+=1;while((var[counter]=strtok(NULL,token))){ counter+=1; }
#define check(var) ( (var) != NULL )
#define not_check(var) ( (var) == NULL )
#define var_check(a) do { if(strcmp(a,"$TEXT")==0){a=app->text;}else if(strcmp(a,"$DEFAULT")==0){a=app->_default;}else if(strcmp(a,"$NONE")==0){a=" ";}else if(strcmp(a,"$NULL")==0){a="";}else if(strcmp(a,"$END-LINE")==0){a="\n";} else if(strcmp(a,"$SYSTEM")==0){a=app->system;} else if(strcmp(a,"$JOIN")==0){a=app->join;}}while(0)
#define init_file_check() num file_size;
#define check_size_file(file,len) do {fseek(file,0,SEEK_END);file_size=ftell(file);fseek(file,0,SEEK_SET); if(file_size<(len-1)){;}else{printf("ERROR:no memory for this file\n");fclose(file);exit(1);}} while(0)
/* func counter */
#define func_counter (long int)(((sizeof(script))/(sizeof(script[0]))))

typedef struct
{
	char system[4];
	char *input;
	num text_len;
	char *text;
	char *_default;
	num command_counter;
	char *command[len];
	num now;
	int flag_now;
	int clear;
	char *join;
	num func_now;
	int safe_mode;
	FILE *file;
	int killer;
	char *killer_list[len];
	num killer_list_counter;
	num killer_counter;
} SYSTEM;
typedef struct {
	char *name;
	void (*func)(SYSTEM *app);
}FUNC;
void clear_text(char *text)
{
	char *read=text;
		while(*read)
		{
		if (*read == '"' || *read == '\'' || *read == '\\' || *read == ';' || *read == '&' || *read == '|' || *read == '$' || *read == '>' || *read == '<')
		{
			*read=' ';
		}else
		{
			*read = *read;
		}
		read+=1;
	}
}
/* func to scripts */
void cmd_run(SYSTEM *app)
{
	(void)app;
	system("ollama");
}
void cmd_print(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		printf("%s\n",app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_log(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		printf("%s",app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_echo(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		printf("%s ",app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_exit(SYSTEM *app)
{
	if(app->killer==1)
	{
		for(app->killer_counter=0;app->killer_counter<app->killer_list_counter;app->killer_counter+=1)
		{
			if(app->safe_mode==1)
			{
				clear_text(app->killer_list[app->killer_counter]);
			}
			sprintf(app->text,"ollama rm \"%s\"",app->killer_list[app->killer_counter]);
			system(app->text);
			free(app->killer_list[app->killer_counter]);
		}
	}
	exit(0);
}
void cmd_killer(SYSTEM *app)
{
	app->killer=1;
}
void cmd_shell(SYSTEM *app)
{
	num counter;
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	counter=1;
	while (check(app->command[app->now+counter]) && strcmp(app->command[app->now+counter],"SHELL-END")!=0)
	{
		var_check(app->command[app->now+counter]);
		strcat(buf,app->command[app->now+counter]);
		strcat(buf,app->join);
		counter+=1;
	}
	system(buf);
	app->now+=counter;
	free(buf);
}
void cmd_list(SYSTEM *app)
{
	(void)app;
	system("ollama list");
}
void cmd_install(SYSTEM *app)
{
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		sprintf(buf,"ollama pull \"%s\"",app->command[app->now+1]);
		system(buf);
		if(app->killer==1)
		{
			init(app->killer_list[app->killer_list_counter],char,(strlen(app->command[app->now+1])+1));
			strcpy(app->killer_list[app->killer_list_counter],app->command[app->now+1]);
			app->killer_list_counter+=1;
		}
		app->now+=1;
	}
	free(buf);
}
void cmd_delete(SYSTEM *app)
{
	if(check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		remove(app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_stop(SYSTEM *app)
{
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		sprintf(buf,"ollama stop \"%s\"",app->command[app->now+1]);
		system(buf);
		app->now+=1;
	}
	free(buf);
}
void cmd_remove(SYSTEM *app)
{
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		sprintf(buf,"ollama rm \"%s\"",app->command[app->now+1]);
		system(buf);
		app->now+=1;
	}
	free(buf);
}
void cmd_safe(SYSTEM *app)
{
	app->safe_mode=1;
}
void cmd_write(SYSTEM *app)
{
	FILE *f;
	char *buf;
	num counter;
	counter=2;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if(check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		while(check(app->command[app->now+counter]) && strcmp(app->command[app->now+counter],"WRITE-IN")!=0 && strcmp(app->command[app->now+counter],"WRITE-INTO")!=0)
	{
			var_check(app->command[app->now+counter]);
			strcat(buf,app->command[app->now+counter]);
			strcat(buf,app->join);
			counter+=1;
	}
	app->now+=counter;
	if(check(app->command[app->now]))
	{
	if(strcmp(app->command[app->now],"WRITE-IN")==0)
	{
		if(check(app->command[app->now+1]))
		{
			var_check(app->command[app->now+1]);
			f=fopen(app->command[app->now+1],"w+");
			if(check(f))
			{
				fprintf(f,"%s",buf);
				app->now+=1;
				fclose(f);
			}
		}
	}
	
	else if(strcmp(app->command[app->now],"WRITE-INTO")==0)
	{
		if(check(app->command[app->now+1]))
		{
			var_check(app->command[app->now+1]);
			f=fopen(app->command[app->now+1],"a+");
			if(check(f))
			{
				fprintf(f,"%s",buf);
				app->now+=1;
				fclose(f);
			}
		}
	}
	}
	}
	free(buf);
}
void cmd_model(SYSTEM *app)
{
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		sprintf(buf,"ollama run \"%s\"",app->command[app->now+1]);
		system(buf);
		app->now+=1;
	}
	free(buf);
}
void cmd_set_default(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		strcpy(app->_default,app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_read(SYSTEM *app)
{
	fgets(app->text,app->text_len,stdin);
	app->text[strcspn(app->text,"\n")]=0;
}
void cmd_add(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		strcat(app->_default,app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_append(SYSTEM *app)
{
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		strcat(app->_default,app->join);
		strcat(app->_default,app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_ask(SYSTEM *app)
{
	char *buf;
	num counter;
	counter=2;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if (check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
			{
				clear_text(app->command[app->now+1]);
			}
		sprintf(buf,"ollama run \"%s\" \"",app->command[app->now+1]);
		while(check(app->command[app->now+counter]) && strcmp(app->command[app->now+counter],"ASK-END")!=0)
		{
			var_check(app->command[app->now+counter]);
			if(app->safe_mode==1)
			{
				clear_text(app->command[app->now+counter]);
			}
			strcat(buf,app->command[app->now+counter]);
			strcat(buf,app->join);
			counter+=1;
		}
		strcat(buf,"\" ");
		if(check(app->command[app->now+(counter+1)]) && check(app->command[app->now+(counter+2)]) && strcmp(app->command[app->now+(counter+1)],"ASK-IN")==0)
		{
			var_check(app->command[app->now+(counter+2)]);
			if(app->safe_mode==1)
			{
				clear_text(app->command[app->now+(counter+2)]);
			}
			strcat(buf,"> \"");
			strcat(buf,app->command[app->now+(counter+2)]);
			strcat(buf,"\"");
			app->now+=2;
		}
		else if(check(app->command[app->now+(counter+1)]) && check(app->command[app->now+(counter+2)]) && strcmp(app->command[app->now+(counter+1)],"ASK-INTO")==0)
		{
			var_check(app->command[app->now+(counter+2)]);
			if(app->safe_mode==1)
			{
				clear_text(app->command[app->now+(counter+2)]);
			}
			strcat(buf,">> \"");
			strcat(buf,app->command[app->now+(counter+2)]);
			strcat(buf,"\"");
			app->now+=2;
		}
		system(buf);
		app->now+=counter;
	}
	free(buf);
}
void cmd_load(SYSTEM *app)
{
	char *buf;
	init(buf,char,app->text_len);
	buf[0]='\0';
	if(check(app->command[app->now+1]) && check(app->command[app->now+2]))
	{
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		var_check(app->command[app->now+2]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+2]);
		}
		sprintf(buf,"ollama run \"%s\" < \"%s\"",app->command[app->now+1],app->command[app->now+2]);
		system(buf);
		app->now+=2;
	}
	free(buf);
}
void cmd_open(SYSTEM *app)
{
	FILE *f;
	char *buf;
	init_file_check();
	init(buf,char,app->text_len);
	buf[0]='\0';
	if(check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		f=fopen(app->command[app->now+1],"r");
		if(check(f))
		{
			check_size_file(f,app->text_len);
			strcpy(app->text,"");
			while(fgets(buf,app->text_len,f))
			{
				strcat(app->text,buf);
			}
			fclose(f);
		}
		app->now+=1;
	}
	free(buf);
}

void cmd_start(SYSTEM *app)
{
	(void)app;
	if(system("ollama --version")!=0)
	{
		exit(1);
	}
}
void cmd_auto_start(SYSTEM *app)
{
	if(system("ollama --version")!=0)
	{
		if(strcmp(app->system,"win")==0)
		{
			system("winget install Ollama.Ollama --accept-package-agreements --accept-source-agreements");
		}else if(strcmp(app->system,"unx")==0)
		{
			system("curl -fsSL https://ollama.com/install.sh | sudo sh");
		}
	}
}
void cmd_init(SYSTEM *app)
{
	(void)app;
	#ifdef _WIN32
		system("start /b ollama serve > NUL 2>&1");
		SetConsoleCP(CP_UTF8);
		SetConsoleOutputCP(CP_UTF8);
	#else
		system("ollama serve > /dev/null 2>&1 &");
	#endif
}

void cmd_memory(SYSTEM *app)
{
	if(check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		app->text_len=atol(app->command[app->now+1]);
		reinit(app->input,char,app->text_len);
		reinit(app->text,char,app->text_len);
		reinit(app->_default,char,app->text_len);
		app->now+=1;
	}
}
void cmd_top(SYSTEM *app)
{
	(void)app;
	system("ollama ps");
}
void cmd_set_join(SYSTEM *app)
{
	if(check(app->command[app->now+1]))
	{
		var_check(app->command[app->now+1]);
		reinit(app->join,char,strlen(app->command[app->now+1])+1);
		strcpy(app->join,app->command[app->now+1]);
		app->now+=1;
	}
}
void cmd_skip(SYSTEM *app)
{
	num counter;
	counter=1;
	while(check(app->command[app->now + counter]) && strcmp(app->command[app->now + counter],"SKIP-END")!=0)
	{
		counter+=1;
	}
	app->now+=counter;
}
void cmd_jump(SYSTEM *app)
{
	if(check(app->command[app->now+1]))
	{
		app->now+=1;
	}
}
void cmd_table(SYSTEM *app)
{
	char *buf;
	if(check(app->command[app->now+1]))
	{
		init(buf,char,app->text_len);
		buf[0]='\0';
		var_check(app->command[app->now+1]);
		if(app->safe_mode==1)
		{
			clear_text(app->command[app->now+1]);
		}
		sprintf(buf,"ollama list > \"%s\" ",app->command[app->now+1]);
		system(buf);
		app->now+=1;
		free(buf);
	}
}
void cmd_no_context_var(SYSTEM *app)
{
	var_check(app->command[app->now]);
	app->func_now=0;
	app->now-=1;
}
/* end */
int main(int argc, char *argv[])
{
	/* init */
	
	/*func init */
	 const FUNC script[]=
	{
		{"RUN",cmd_run},
		{"MODEL",cmd_model},
		{"INIT",cmd_init},
		{"SET",cmd_set_default},
		{"ADD",cmd_add},
		{"APPEND",cmd_append},
		{"ASK",cmd_ask},
		{"MEMORY",cmd_memory},
		{"START",cmd_start},
		{"AUTO-START",cmd_auto_start},
		{"READ",cmd_read},
		{"OPEN",cmd_open},
		{"LOAD",cmd_load},
		{"REMOVE",cmd_remove},
		{"STOP",cmd_stop},
		{"TOP",cmd_top},
		{"LOG",cmd_log},
		{"PRINT",cmd_print},
		{"ECHO",cmd_echo},
		{"INSTALL",cmd_install},
		{"LIST",cmd_list},
		{"SHELL",cmd_shell},
		{"EXIT",cmd_exit},
		{"WRITE",cmd_write},
		{"SET_JOIN",cmd_set_join},
		{"SAFE_MODE",cmd_safe},
		{"DELETE",cmd_delete},
		{"KILLER",cmd_killer},
		{"SKIP",cmd_skip},
		{"JUMP",cmd_jump},
		{"TABLE",cmd_table},
		/* no context var */
		{"$TEXT",cmd_no_context_var},
		{"$DEFAULT",cmd_no_context_var},
		{"$JOIN",cmd_no_context_var}
	};
	/* script end init */
	
	
	/* init system */
	SYSTEM app;
	init_file_check();
	app.text_len=len;
	app.clear=0;
	app.safe_mode=0;
	app.killer=0;
	#ifdef _WIN32
		strcpy(app.system,"win");
	#else
		strcpy(app.system,"unx");
	#endif
	/* init input */
	app.file=NULL;
	init(app.input,char,app.text_len);
	app.input[0]='\0';
	app.command_counter=0;
	/* init vars */
	init(app.text,char,app.text_len);
	init(app._default,char,app.text_len);
	app.text[0] = '\0';
	app._default[0] = '\0';
	init(app.join,char,2);
	strcpy(app.join," ");
	app.killer_list_counter=0;
	/* end init */
	
	/* flags */
	for(app.flag_now=1;app.flag_now<argc;app.flag_now+=1)
	{
		if(strcmp(argv[app.flag_now],"-Clear")==0)
		{
			app.clear=1;
		}
		else if(strcmp(argv[app.flag_now],"-Memory")==0)
		{
			if(check(argv[app.flag_now+1]))
			{
				app.text_len=atol(argv[app.flag_now+1]);
				app.flag_now+=1;
				reinit(app.input,char,app.text_len);
				reinit(app.text,char,app.text_len);
				reinit(app._default,char,app.text_len);
			}
		}
		else if(strcmp(argv[app.flag_now],"-Join")==0)
		{
			if(check(argv[app.flag_now+1]))
			{
				
				reinit(app.join,char,strlen(argv[app.flag_now+1])+1);
				strcpy(app.join,argv[app.flag_now+1]);
				app.flag_now+=1;
			}
		}
		else if(strcmp(argv[app.flag_now],"-Run")==0)
		{
			if(check(argv[app.flag_now+1]))
			{
				app.file=fopen(argv[app.flag_now+1],"r");
				app.flag_now+=1;
			}
		}
		else if(strcmp(argv[app.flag_now],"-Safe")==0)
		{
			app.safe_mode=1;
		}
		else if(strcmp(argv[app.flag_now],"-Killer")==0)
		{
			app.killer=1;
		}
		else if(strcmp(argv[app.flag_now],"-Text")==0)
		{
			if(check(argv[app.flag_now+1]))
			{
				strcpy(app.text,argv[app.flag_now+1]);
				app.flag_now+=1;
			}
		}
		else if(strcmp(argv[app.flag_now],"-Default")==0)
		{
			if(check(argv[app.flag_now+1]))
			{
				strcpy(app._default,argv[app.flag_now+1]);
				app.flag_now+=1;
			}
		}
	}
	/* end flags */
	if(app.clear==0)
	{
	/* logo */
	printf("-<[ %% lamingo %% ]>-\n");
	printf("creator:\n");
	printf("--Rost999dev\n");
	/* end logo drawning */
	}
	/* start loop */
	while(1)
	{
		app.command_counter=0;
		/* prompt */
		if(app.clear==0)
		{
		printf("lamingo%%>>");
		}
		fflush(stdout);
		/* check input */
		if(not_check(app.file))
		{
			if (fgets(app.input,app.text_len,stdin) == NULL ) 
			{
				exit(1);
			}
		}else
		{
			if(check(app.file))
			{
				check_size_file(app.file,app.text_len);
				while(fgets(app.text,app.text_len,app.file))
				{
					app.text[strcspn(app.text,"\n")]=' ';
					strcat(app.input,app.text);
				}
				strcpy(app.text,"");
			}
		}
		/* clear input */
		clear_input(app.input);
		/* parse */
		split(app.command,app.input," ",app.command_counter);
		/* check commands */
		if (app.input[0]=='\0')
		{
			continue;
		}
		if (not_check(app.command[0]))
		{
			continue;
		}
		/* find commands */
		for(app.now = 0;app.now < app.command_counter;app.now += 1)
		{
			for(app.func_now=0;app.func_now<func_counter;app.func_now+=1){
				/* commands */
				if(strcmp(script[app.func_now].name,app.command[app.now])==0)
				{
					script[app.func_now].func(&app);
					break;
				}
				/* end of commands */
			}
		}
		if(check(app.file))
		{
			fclose(app.file);
			exit(0);
		}
		if(app.killer==1)
	{
		for(app.killer_counter=0;app.killer_counter<app.killer_list_counter;app.killer_counter+=1)
		{
			if(app.safe_mode==1)
			{
				clear_text(app.killer_list[app.killer_counter]);
			}
			sprintf(app.text,"ollama rm \"%s\"",app.killer_list[app.killer_counter]);
			system(app.text);
			free(app.killer_list[app.killer_counter]);
		}
	}
	}
	/* end loop */
	
	
	/* end */
	return 0;
}
