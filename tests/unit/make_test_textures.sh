#!/bin/bash
# Textures de test du 12 (meme awk que gen_maps.sh) en attendant Q1 (A).
# Depuis la racine : bash tests/unit/make_test_textures.sh
# textures/test/ n'est PAS ignore : ne pas commiter ces fichiers.
T=textures/test
mkdir -p "$T"
xpm() {
	awk -v n="$1" -v bg="$2" -v fg="$3" 'BEGIN {
		printf "/* XPM */\nstatic char *%s[] = {\n\"64 64 2 1\",\n", n;
		printf "\". c %s\",\n\"# c %s\",\n", bg, fg;
		for (y = 0; y < 64; y++) {
			l = "";
			for (x = 0; x < 64; x++)
				l = l ((x < 8 || (y < 8 && x < 32)) ? "#" : ".");
			printf "\"%s\"%s\n", l, (y < 63) ? "," : "";
		}
		print "};";
	}' > "$T/$1.xpm"
}
xpm no "#1D3557" "#F1FAEE"
xpm so "#6A040F" "#FFBA08"
xpm we "#2D6A4F" "#D8F3DC"
xpm ea "#5A189A" "#E0AAFF"
printf 'this is not an xpm\n' > "$T/corrupt.xpm"
