# Libasm

![common core](https://img.shields.io/badge/common%20core-gray?style=flat&logo=42)
![grade 115/100](https://img.shields.io/badge/grade-115%2F100-blue?style=flat&logo=42)

Collection of libc functions re-implemented in 64-bit x86 assembly (with tests).  
![example](example.webp)

Subject: ![en.subject.pdf](en.subject.pdf)

## Functions

- ft_strlen (man 3 strlen)
- ft_strcpy (man 3 strcpy)
- ft_strcmp (man 3 strcmp)
- ft_write (man 2 write)
- ft_read (man 2 read)
- ft_strdup (man 3 strdup)
- ft_atoi_base (![c4](c4.pdf?raw=1#chapter.8))
- ft_list_push_front (![c12](c12.pdf?raw=1#chapter.4))
- ft_list_size (![c12](c12.pdf?raw=1#chapter.5))

## Requirements

- Make
- clang
- nasm

## Usage

- Clone the repo: `git clone https://github.com/theo-guerin-42-cursus/libasm.git`
- Build the library and tests: `make` or `make bonus`
- Run the tests: `./test`
