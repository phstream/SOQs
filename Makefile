
all: soqctl soq-service

soqctl: soqctl.c
	gcc -o soqctl soqctl.c soqtools.c

soq-service: soq-service.c
	gcc -o soq-service soq-service.c soqtools.c

clean:
	rm -f soqctl soq-service
