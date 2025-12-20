// Пункт 4: Работа с историей команд - ИСПРАВЛЕННАЯ ВЕРСИЯ
    char history_path[1024];
    char *home = getenv("HOME");
    
    if (home != NULL) {
        // Создаем полный путь к файлу истории в домашней директории
        snprintf(history_path, sizeof(history_path), "%s/.kubsh_history", home);
    } else {
        // Если HOME не установлен, используем текущую директорию
        strcpy(history_path, ".kubsh_history");
    }
    
    // Инициализация истории
    using_history();
    
    // Загружаем историю из файла, если он существует
    if (access(history_path, F_OK) == 0) {
        read_history(history_path);
    }
    
    // Ограничиваем размер истории (опционально)
    stifle_history(1000);


    printf("Kubsh started. Type 'exit' or '\\q' to quit.\n");
    
    char *input;
    while (true) {
        input = readline("$ ");

        if (signal_received) {
            signal_received = 0;
            // Продолжаем работу после SIGHUP
        }

        // Пункт 2: Выход по Ctrl+D
        if (input == NULL) {
            printf("\n");
            break; // Ctrl+D
        }

        // Пропускаем пустые строки
        if (strlen(input) == 0) {
            free(input);
            continue;
        }
        add_history(input);
write_history(history(history_path));


// Пункт 4: Сохранение истории при выходе
    write_history(HISTORY_FILE);
    return 0;


ser@user-VirtualBox:~/shell$ ./tests/check.sh
=== ПРОВЕРКА KUBSH (11 пунктов) ===

rm -f kubsh kubsh.deb
rm -rf kubsh-package
gcc kubsh.c vfs.c -lreadline -lfuse3 -o kubsh
kubsh.c: In function ‘main’:
kubsh.c:191:5: error: expected expression before ‘/’ token
  191 |     / Пункт 4: Работа с историей команд - ИСПРАВЛЕННАЯ ВЕРСИЯ
      |     ^
kubsh.c:197:18: error: ‘history_path’ undeclared (first use in this function); did you mean ‘history_base’?
  197 |         snprintf(history_path, sizeof(history_path), "%s/.kubsh_history", home);
      |                  ^~~~~~~~~~~~
      |                  history_base
kubsh.c:197:18: note: each undeclared identifier is reported only once for each function it appears in
kubsh.c:238:23: warning: implicit declaration of function ‘history’; did you mean ‘history_get’? [-Wimplicit-function-declaration]
  238 |         write_history(history(history_path);
      |                       ^~~~~~~
      |                       history_get
kubsh.c:238:44: error: expected ‘)’ before ‘;’ token
  238 |         write_history(history(history_path);
      |                      ~                     ^
      |                                            )
kubsh.c:270:21: error: expected ‘;’ before ‘}’ token
  270 |         free(input);
      |                     ^
      |                     ;
  271 |     }
      |     ~                
make: *** [Makefile:2: build] Ошибка 1
1. Тест базового ввода-вывода...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
2. Тест цикла и выхода по EOF...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
3. Тест команды выхода \q...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
4. Тест истории команд...
./tests/check.sh: строка 30: ./kubsh: Нет такого файла или каталога
✗ FAIL
5. Тест команды echo...
./tests/check.sh: строка 35: ./kubsh: Нет такого файла или каталога
✗ FAIL
6. Тест проверки команд...
✗ FAIL
7. Тест вывода переменных окружения...
./tests/check.sh: строка 45: ./kubsh: Нет такого файла или каталога
✗ FAIL
8. Тест выполнения бинарника...
./tests/check.sh: строка 50: ./kubsh: Нет такого файла или каталога
✗ FAIL
9. Тест обработки SIGHUP...
./tests/check.sh: строка 55: ./kubsh: Нет такого файла или каталога
✗ FAIL
10. Тест информации о диске...
./tests/check.sh: строка 64: ./kubsh: Нет такого файла или каталога
✓ PASS
✗ FAIL
11. Тест VFS пользователей...
✗ FAIL

=== ИТОГ ===
Пройдено: 1/11
Не пройдено: 11/11
❌ ЕСТЬ ОШИБКИ



// Пункт 4: Работа с историей команд - ИСПРАВЛЕННАЯ ВЕРСИЯ
    char history_path[1024];
    char *home = getenv("HOME");
    
    if (home != NULL) {
        // Создаем полный путь к файлу истории в домашней директории
        snprintf(history_path, sizeof(history_path), "%s/.kubsh_history", home);
    } else {
        // Если HOME не установлен, используем текущую директорию
        strcpy(history_path, ".kubsh_history");
    }
    
    // Инициализация истории
    using_history();
    
    // Загружаем историю из файла, если он существует
    if (access(history_path, F_OK) == 0) {
        read_history(history_path);
    }
    
    // Ограничиваем размер истории (опционально)
    stifle_history(1000);

// Пункт 4: Работа с историей команд
    using_history();
    read_history(HISTORY_FILE);

    printf("Kubsh started. Type 'exit' or '\\q' to quit.\n");
    
    char *input;
    while (true) {
        input = readline("$ ");

        if (signal_received) {
            signal_received = 0;
            // Продолжаем работу после SIGHUP
        }



user@user-VirtualBox:~/shell$ ./tests/check.sh
=== ПРОВЕРКА KUBSH (11 пунктов) ===

rm -f kubsh kubsh.deb
rm -rf kubsh-package
gcc kubsh.c vfs.c -lreadline -lfuse3 -o kubsh
1. Тест базового ввода-вывода...
✓ PASS
✗ FAIL
2. Тест цикла и выхода по EOF...
✓ PASS
3. Тест команды выхода \q...
Kubsh started. Type 'exit' or '\q' to quit.
$ \q
Exiting kubsh.
✓ PASS
4. Тест истории команд...
✗ FAIL
5. Тест команды echo...
✓ PASS
6. Тест проверки команд...
Kubsh started. Type 'exit' or '\q' to quit.
$ invalid_command
invalid_command: command not found
$ 
✓ PASS
7. Тест вывода переменных окружения...
✗ FAIL
8. Тест выполнения бинарника...
✓ PASS
9. Тест обработки SIGHUP...
Kubsh started. Type 'exit' or '\q' to quit.
$ 
✓ PASS
10. Тест информации о диске...
✓ PASS
11. Тест VFS пользователей...
Kubsh started. Type 'exit' or '\q' to quit.
$ \q
Exiting kubsh.
✗ FAIL

=== ИТОГ ===
Пройдено: 8/11
Не пройдено: 4/11
❌ ЕСТЬ ОШИБКИ









user@user-VirtualBox:~/shell$ cat Makefile
build:
	gcc kubsh.c vfs.c -lreadline -lfuse3 -o kubsh

run:
	./kubsh

deb:
	mkdir -p kubsh-package/DEBIAN
	mkdir -p kubsh-package/usr/local/bin
	echo "Package: kubsh" > kubsh-package/DEBIAN/control
	echo "Version: 1.0" >> kubsh-package/DEBIAN/control
	echo "Section: utils" >> kubsh-package/DEBIAN/control
	echo "Architecture: amd64" >> kubsh-package/DEBIAN/control
	echo "Maintainer: Student" >> kubsh-package/DEBIAN/control
	echo "Description: Custom shell" >> kubsh-package/DEBIAN/control
	cp kubsh kubsh-package/usr/local/bin/
	dpkg-deb --build kubsh-package
	mv kubsh-package.deb kubsh.deb

clean:
	rm -f kubsh kubsh.deb
	rm -rf kubsh-package


user@user-VirtualBox:~/shell$ make build
gcc kubsh.c vfs.c -lreadline -o kubsh
vfs.c: In function ‘users_rmdir’:
vfs.c:138:61: warning: ‘%s’ directive output may be truncated writing up to 255 bytes into a region of size 240 [-Wformat-truncation=]
  138 |         snprintf(command, sizeof(command), "sudo userdel -r %s", username);
      |                                                             ^~   ~~~~~~~~
vfs.c:138:9: note: ‘snprintf’ output between 17 and 272 bytes into a destination of size 256
  138 |         snprintf(command, sizeof(command), "sudo userdel -r %s", username);
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/usr/bin/ld: /tmp/ccOMZJy0.o: в функции «start_users_vfs»:
vfs.c:(.text+0x688): undefined reference to `fuse_main_real'
collect2: error: ld returned 1 exit status
make: *** [Makefile:2: build] Ошибка 1



user@user-VirtualBox:~/shell$ make build
gcc kubsh.c vfs.c -lreadline -o kubsh
vfs.c: In function ‘start_users_vfs’:
vfs.c:178:16: warning: too many arguments for format [-Wformat-extra-args]
  178 |         printf("VFS go in %d, montirovana v $s\n", pid, mount_point);
      |                ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
vfs.c: In function ‘users_rmdir’:
vfs.c:138:61: warning: ‘%s’ directive output may be truncated writing up to 255 bytes into a region of size 240 [-Wformat-truncation=]
  138 |         snprintf(command, sizeof(command), "sudo userdel -r %s", username);
      |                                                             ^~   ~~~~~~~~
vfs.c:138:9: note: ‘snprintf’ output between 17 and 272 bytes into a destination of size 256
  138 |         snprintf(command, sizeof(command), "sudo userdel -r %s", username);
      |         ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/usr/bin/ld: /tmp/ccpAzdTT.o: в функции «start_users_vfs»:
vfs.c:(.text+0x688): undefined reference to `fuse_main_real'
collect2: error: ld returned 1 exit status
make: *** [Makefile:2: build] Ошибка 1

   GNU nano 7.2                                                                                                         vfs.c                                                                                                                  
#define FUSE_USE_VERSION 31
#define MAX_USERS 1000
#include <fuse3/fuse.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <pwd.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

static int vfs_pid = -1;

//  Структура для хранения информации о пользователях ===
typedef struct {
    char name[256];
    uid_t uid;
    char home[1024];
    char shell[1024];
} user_info_t;

static user_info_t *users_list = NULL;
static int users_count = 0;

int get_users_list() {
  
    users_count = 1;
    users_list = malloc(sizeof(user_info_t));
    strcpy(users_list[0].name, "testuser");
    users_list[0].uid = 1000;
    strcpy(users_list[0].home, "/home/testuser");
    strcpy(users_list[0].shell, "/bin/bash");
    return 1;
}


void free_users_list() {

    if (users_list) free(users_list);
    users_list = NULL;
    users_count = 0;
}


static int users_readdir(
    const char *path, 
    void *buf, 
    fuse_fill_dir_t filler,
    off_t offset,
   struct fuse_file_info *fi,
    enum fuse_readdir_flags flags
) {
filler(buf, ".", NULL, 0, 0);
    filler(buf, "..", NULL, 0, 0);
    
    if (strcmp(path, "/") == 0) {
        for (int i = 0; i < users_count; i++) {
            filler(buf, users_list[i].name, NULL, 0, 0);
        }
    } else {
        filler(buf, "id", NULL, 0, 0);
        filler(buf, "home", NULL, 0, 0);
        filler(buf, "shell", NULL, 0, 0);
    }
    return 0;
}


static int users_open(const char *path, struct fuse_file_info *fi) {
}


static int users_read(
    const char *path, 
    char *buf, 
    size_t size,
    off_t offset,
    struct fuse_file_info *fi
) {
    char content[256];
    snprintf(content, sizeof(content), "test content\n");
    
    if (offset >= strlen(content)) return 0;
    if (offset + size > strlen(content)) size = strlen(content) - offset;
    
    memcpy(buf, content + offset, size);
    return size;
}


static int users_getattr(const char *path, struct stat *stbuf,
                         struct fuse_file_info *fi) {
 memset(stbuf, 0, sizeof(struct stat));
    
    if (strcmp(path, "/") == 0) {
        stbuf->st_mode = S_IFDIR | 0755;
        stbuf->st_nlink = 2;
} else {
        stbuf->st_mode = S_IFREG | 0644;
        stbuf->st_nlink = 1;
        stbuf->st_size = 1024;
    }
    return 0;
}


static int users_mkdir(const char *path, mode_t mode) {
printf("CREATE USER: %s\n", path);
    
    
    char username[256];
    if (sscanf(path, "/%255s", username) == 1) {

        char command[512];
        snprintf(command, sizeof(command), "sudo adduser --disabled-password --gecos '' %s", username);


        int result = system(command);
        if (result == 0) {
            printf("User %s created successfully\n", username);
            return 0;
        }
    }
    return -EPERM;
}

static int users_rmdir(const char *path) {
    printf("DELETE USER: %s\n", path);
    
    char username[256];
    if (sscanf(path, "/%255s", username) == 1) {
        char command[256];
        snprintf(command, sizeof(command), "sudo userdel -r %s", username);

        int result = system(command);
        if (result == 0) {
            printf("User %s deleted successfully\n", username);
            return 0;
        }
    }
    return -EPERM;
}

static struct fuse_operations users_oper= {
        .getattr = users_getattr,
     .open = users_open,
        .read = users_read,
        .readdir = users_readdir,
        .mkdir = users_mkdir,
        .rmdir = users_rmdir,
};

int start_users_vfs(const char *mount_point){
        int pid = fork();
        if(pid == 0){
          char *fuse_argv[] = {
                "users_vff",
                "-f",
                "-s",
                (char*)mount_point,
                NULL
                };
        if(get_users_list() <= 0) {
          fprintf(stderr, "ne udalos poluchit list users\n");
          exit(1);
        }
        int ret = fuse_main(4, fuse_argv, &users_oper, NULL);

        free_users_list();
        exit(ret);
   }else{
        vfs_pid;
        printf("VFS go in %d, montirovana v $s\n", pid, mount_point);
        return 0;
        }       
}

void stop_users_vfs(){
     if(vfs_pid != -1){
        kill(vfs_pid, SIGTERM);
        waitpid(vfs_pid, NULL, 0);
        vfs_pid = -1;
        printf("VFS stopped\n");
        }
}
                                                                                                   
 




user@user-VirtualBox:~/shell$ make build
Makefile:48: *** пропущен разделитель.  Останов.
user@user-VirtualBox:~/shell$ make run
Makefile:48: *** пропущен разделитель.  Останов.
user@user-VirtualBox:~/shell$ 


error: не удалось отправить некоторые ссылки в «https://github.com/Unamrr/linux.git»



docker build -f Dockerfile.build -t  kubsh_image .
[+] Building 30.9s (2/2) FINISHED                                                                                                                                                                                              docker:default
 => [internal] load build definition from Dockerfile.build                                                                                                                                                                               0.0s
 => => transferring dockerfile: 168B                                                                                                                                                                                                     0.0s
 => ERROR [internal] load metadata for docker.io/library/debian:bullseye                                                                                                                                                                30.8s
------
 > [internal] load metadata for docker.io/library/debian:bullseye:
------
Dockerfile.build:1
--------------------
   1 | >>> FROM debian:bullseye
   2 |     
   3 |     RUN apt-get update && \
--------------------
ERROR: failed to solve: DeadlineExceeded: DeadlineExceeded: DeadlineExceeded: debian:bullseye: failed to resolve source metadata for docker.io/library/debian:bullseye: failed to authorize: DeadlineExceeded: failed to fetch anonymous token: Get "https://auth.docker.io/token?scope=repository%3Alibrary%2Fdebian%3Apull&service=registry.docker.io": dial tcp 98.83.53.163:443: i/o timeout
user@user-VirtualBox:~/docker$ 

463463673737

 
 user@user-VirtualBox:~/docker$ docker run -v $(pwd):/opt kubsh_image
/docker-entrypoint.sh: /docker-entrypoint.d/ is not empty, will attempt to perform configuration
/docker-entrypoint.sh: Looking for shell scripts in /docker-entrypoint.d/
/docker-entrypoint.sh: Launching /docker-entrypoint.d/10-listen-on-ipv6-by-default.sh
10-listen-on-ipv6-by-default.sh: info: Getting the checksum of /etc/nginx/conf.d/default.conf
10-listen-on-ipv6-by-default.sh: info: Enabled listen on IPv6 in /etc/nginx/conf.d/default.conf
/docker-entrypoint.sh: Sourcing /docker-entrypoint.d/15-local-resolvers.envsh
/docker-entrypoint.sh: Launching /docker-entrypoint.d/20-envsubst-on-templates.sh
/docker-entrypoint.sh: Launching /docker-entrypoint.d/30-tune-worker-processes.sh
/docker-entrypoint.sh: Configuration complete; ready for start up
2025/11/22 10:52:19 [notice] 1#1: using the "epoll" event method
2025/11/22 10:52:19 [notice] 1#1: nginx/1.29.3
2025/11/22 10:52:19 [notice] 1#1: built by gcc 14.2.0 (Debian 14.2.0-19) 
2025/11/22 10:52:19 [notice] 1#1: OS: Linux 6.8.0-45-generic
2025/11/22 10:52:19 [notice] 1#1: getrlimit(RLIMIT_NOFILE): 1048576:1048576
2025/11/22 10:52:19 [notice] 1#1: start worker processes
2025/11/22 10:52:19 [notice] 1#1: start worker process 29
2025/11/22 10:52:19 [notice] 1#1: start worker process 30
^C2025/11/22 10:52:54 [notice] 1#1: signal 2 (SIGINT) received, exiting
**************************
user@user-VirtualBox:~/docker$ docker build -f Dockerfile.build -t kubsh_image .
[+] Building 31.0s (2/2) FINISHED                                docker:default
 => [internal] load build definition from Dockerfile.build                 0.0s
 => => transferring dockerfile: 176B                                       0.0s
 => ERROR [internal] load metadata for docker.io/library/debian:latest    30.9s
------
 > [internal] load metadata for docker.io/library/debian:latest:
------
Dockerfile.build:1
--------------------
   1 | >>> FROM debian
   2 |     
   3 |     RUN apt-get update && apt-get install -y --no-install-recommends gcc make libfuse3-dev libreadline-dev
--------------------
ERROR: failed to solve: DeadlineExceeded: DeadlineExceeded: DeadlineExceeded: debian: failed to resolve source metadata for docker.io/library/debian:latest: failed to authorize: DeadlineExceeded: failed to fetch anonymous token: Get "https://auth.docker.io/token?scope=repository%3Alibrary%2Fdebian%3Apull&service=registry.docker.io": dial tcp 54.236.114.2:443: i/o timeout
************************
user@user-VirtualBox:~/docker$ docker images
REPOSITORY    TAG       IMAGE ID       CREATED       SIZE
kubsh_image   latest    a3561f55db7b   2 weeks ago   152MB
mynginx       latest    a3561f55db7b   2 weeks ago   152MB
nginx         latest    d261fd19cb63   3 weeks ago   152MB
hello-world   latest    d2c94e258dcb   2 years ago   13.3kB

user@user-VirtualBox:~/docker$ docker run kubsh_image
/docker-entrypoint.sh: /docker-entrypoint.d/ is not empty, will attempt to perform configuration
/docker-entrypoint.sh: Looking for shell scripts in /docker-entrypoint.d/
/docker-entrypoint.sh: Launching /docker-entrypoint.d/10-listen-on-ipv6-by-default.sh
10-listen-on-ipv6-by-default.sh: info: Getting the checksum of /etc/nginx/conf.d/default.conf
10-listen-on-ipv6-by-default.sh: info: Enabled listen on IPv6 in /etc/nginx/conf.d/default.conf
/docker-entrypoint.sh: Sourcing /docker-entrypoint.d/15-local-resolvers.envsh
/docker-entrypoint.sh: Launching /docker-entrypoint.d/20-envsubst-on-templates.sh
/docker-entrypoint.sh: Launching /docker-entrypoint.d/30-tune-worker-processes.sh
/docker-entrypoint.sh: Configuration complete; ready for start up
2025/11/29 10:07:01 [notice] 1#1: using the "epoll" event method
2025/11/29 10:07:01 [notice] 1#1: nginx/1.29.3
2025/11/29 10:07:01 [notice] 1#1: built by gcc 14.2.0 (Debian 14.2.0-19) 
2025/11/29 10:07:01 [notice] 1#1: OS: Linux 6.8.0-45-generic
2025/11/29 10:07:01 [notice] 1#1: getrlimit(RLIMIT_NOFILE): 1048576:1048576
2025/11/29 10:07:01 [notice] 1#1: start worker processes
2025/11/29 10:07:01 [notice] 1#1: start worker process 29
2025/11/29 10:07:01 [notice] 1#1: start worker process 30
2025/11/29 10:07:21 [notice] 1#1: signal 28 (SIGWINCH) received

user@user-VirtualBox:~/docker$ docker network ls
NETWORK ID     NAME      DRIVER    SCOPE
69eac7d728f0   bridge    bridge    local
880dad800780   host      host      local
a3decffe3f3d   none      null      local

user@user-VirtualBox:~/docker$ docker run --rm busybox ping -c 3 8.8.8.8
Unable to find image 'busybox:latest' locally
latest: Pulling from library/busybox
e59838ecfec5: Pull complete 
Digest: sha256:e3652a00a2fabd16ce889f0aa32c38eec347b997e73bd09e69c962ec7f8732ee
Status: Downloaded newer image for busybox:latest
PING 8.8.8.8 (8.8.8.8): 56 data bytes

--- 8.8.8.8 ping statistics ---
3 packets transmitted, 0 packets received, 100% packet loss


user@user-VirtualBox:~/docker$ docker build -f Dockerfile.build -t kubsh_image . --network=host
[+] Building 0.1s (5/5) FINISHED                                                                                                                                                                                               docker:default
 => [internal] load build definition from Dockerfile.build                                                                                                                                                                               0.0s
 => => transferring dockerfile: 70B                                                                                                                                                                                                      0.0s
 => [internal] load metadata for docker.io/library/hello-world:latest                                                                                                                                                                    0.0s
 => [internal] load .dockerignore                                                                                                                                                                                                        0.0s
 => => transferring context: 2B                                                                                                                                                                                                          0.0s
 => CACHED [1/1] FROM docker.io/library/hello-world:latest                                                                                                                                                                               0.0s
 => exporting to image                                                                                                                                                                                                                   0.0s
 => => exporting layers                                                                                                                                                                                                                  0.0s
 => => writing image sha256:d8b02de37449f92e6b735b204ace6c1af1259aadb47c3f5f5a9865479b4e79ac                                                                                                                                             0.0s
 => => naming to docker.io/library/kubsh_image    

 user@user-VirtualBox:~/shell$ ./tests/check.sh
=== ПРОВЕРКА KUBSH (11 пунктов) ===

Makefile:48: *** пропущен разделитель.  Останов.
Makefile:48: *** пропущен разделитель.  Останов.
1. Тест базового ввода-вывода...
✓ PASS
✗ FAIL
2. Тест цикла и выхода по EOF...
✓ PASS
3. Тест команды выхода \q...
Kubsh started. Type 'exit' or '\q' to quit.
$ \q
Exiting kubsh.
✓ PASS
4. Тест истории команд...
✗ FAIL
5. Тест команды echo...
✓ PASS
6. Тест проверки команд...
Kubsh started. Type 'exit' or '\q' to quit.
$ invalid_command
invalid_command: command not found
$ 
✓ PASS
7. Тест вывода переменных окружения...
✗ FAIL
8. Тест выполнения бинарника...
✓ PASS
9. Тест обработки SIGHUP...
Kubsh started. Type 'exit' or '\q' to quit.
$ 
✓ PASS
10. Тест информации о диске...
✓ PASS
11. Тест VFS пользователей...
Kubsh started. Type 'exit' or '\q' to quit.
$ \q
Exiting kubsh.
✗ FAIL

=== ИТОГ ===
Пройдено: 8/11
Не пройдено: 4/11
❌ ЕСТЬ ОШИБКИ
************
user@user-VirtualBox:~/shell$ ./tests/check.sh
=== ПРОВЕРКА KUBSH (11 пунктов) ===

rm -f kubsh kubsh.deb
rm -rf kubsh-package
gcc kubsh.c vfs.c -lreadline -lfuse3 -o kubsh
kubsh.c: In function ‘main’:
kubsh.c:242:9: error: expected ‘}’ before ‘else’
  242 |         else {
      |         ^~~~
make: *** [Makefile:2: build] Ошибка 1
1. Тест базового ввода-вывода...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
2. Тест цикла и выхода по EOF...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
3. Тест команды выхода \q...
timeout: не удалось выполнить команду «./kubsh»: Нет такого файла или каталога
✗ FAIL
4. Тест истории команд...
./tests/check.sh: строка 30: ./kubsh: Нет такого файла или каталога
✗ FAIL
5. Тест команды echo...
./tests/check.sh: строка 35: ./kubsh: Нет такого файла или каталога
✗ FAIL
6. Тест проверки команд...
✗ FAIL
7. Тест вывода переменных окружения...
./tests/check.sh: строка 45: ./kubsh: Нет такого файла или каталога
✗ FAIL
8. Тест выполнения бинарника...
./tests/check.sh: строка 50: ./kubsh: Нет такого файла или каталога
✗ FAIL
9. Тест обработки SIGHUP...
./tests/check.sh: строка 55: ./kubsh: Нет такого файла или каталога
✗ FAIL
10. Тест информации о диске...
./tests/check.sh: строка 64: ./kubsh: Нет такого файла или каталога
✓ PASS
✗ FAIL
11. Тест VFS пользователей...
✗ FAIL

=== ИТОГ ===
Пройдено: 1/11
Не пройдено: 11/11
❌ ЕСТЬ ОШИБКИ

// Пункт 7: Вывод переменной окружения
        else if (strncmp(input, "\\e", 2) == 0) {
            char *var_name = input + 2;
            while (*var_name == ' ') var_name++;
            print_env_var(var_name);
        if (strlen(var_name) == 0) {
        printf("Usage : \\e VARNAME or \\e $VARNAME \n");
        } else {
         print_env_var(var_name);
        }
