#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
	FILE	*f;
	int	brightness;
	char	*arg, *filename;

	filename = "/sys/class/backlight/gmux_backlight/brightness";
	if (argc != 2)
		errx(1, "specify up/down or brightness level");
	arg = argv[1];
	f = fopen(filename, "r+");
	if (!f)
		err(1, "open %s", filename);
	if (1 != fscanf(f, "%d", &brightness))
		errx(1, "parse error in %s", filename);
	if (!strcmp(arg, "up"))
	{
		brightness += 50;
		// TODO clamp at reasonable upper bound
	}
	else if (!strcmp(arg, "down"))
	{
		brightness -= 50;
		if (brightness < 0)
			brightness = 0;
	}
	else
	{
		brightness = atoi(arg);
		if (!brightness)
			if (strcmp(arg, "0"))
				errx(1, "brightness level out of range");
	}
	rewind(f);
	fprintf(f, "%d\n", brightness);
	fclose(f);
	return 0;
}
