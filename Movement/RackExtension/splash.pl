# Copyright 2013 Blamsoft, Inc.

use strict;
use warnings;
use POSIX;
use constant true => 1;
use constant false => 0;

# Read splash.bmp
open (MYFILE, "./splash.bmp") or die "can't open file: $!";
binmode(MYFILE);
my $char;
my @bytes = ();
while (read(MYFILE, $char, 1)) {
    my $byte = ord($char);
    push @bytes, $byte;
    #print "$byte\n";
}
close MYFILE;

my $width = $bytes[0x12] + 256*$bytes[0x13];
my $height = $bytes[0x16] + 256*$bytes[0x17];
print "width $width, height $height\n";
my $bits_per_pixel = $bytes[0x1c] + 256*$bytes[0x1d];
print "bits per pixel $bits_per_pixel\n";
my $compression = $bytes[0x1e] + 256*$bytes[0x1f];
print "compression $compression\n";
my $bitmap_data_size = $bytes[0x22] + 256*$bytes[0x23];
print "bitmap data size $bitmap_data_size\n";
my $start_address = int(@bytes) - $bitmap_data_size;
printf "start address 0x%02X\n", $start_address;
my $width_bytes = 4*ceil(ceil($width/8)/4);
my $total_bytes = $width_bytes*$height;
print "total bytes $total_bytes\n";

my @lua = ();
push @lua, "function splash(seconds)\n";
push @lua, "    local r = 255\n";
push @lua, "    local g = 25\n";
push @lua, "    local b = 25\n";

my $seconds = 0;
my $y = 0.5;
for (my $i = 0; $i < $height; $i++) {
    my $end_seconds = $seconds + 2.5;
    push @lua, "    if seconds > $seconds and seconds < $end_seconds then\n";
    $seconds += 0.05;
    my $x = 0;
    my $line = 0;
    for (my $j = 0; $j < $width_bytes; $j++) {
        my $flipped_y = $height-$y-1;
        my $byte = $bytes[$start_address+$i*$width_bytes+$j];
        if (($byte & 0x80) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x40) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x20) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x10) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x08) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x04) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x02) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
        if (($byte & 0x01) == 0 and $x < $width) {
            if (!$line) {
                push @lua, "        jbox_display.draw_line({x=$x, y=$flipped_y}, ";
                $line++;
            }
        }
        elsif ($line) {
            push @lua, "{x=".($x-1).", y=$flipped_y}, {r=r, g=g, b=b})\n";
            $line = 0;
        }
        $x++;
    }
    #if ($line) {
    #    push @lua, "$x, $y, 255, 0, 0)\n";
    #}
    push @lua, "    end\n";
    $y++;
}

push @lua, "end\n";

foreach my $text (@lua) {
    #print "$text";
}

my @display = ();
open (MYFILE, "./display.lua");
while (<MYFILE>) {
    if (/--\s*splash/) {
        push @display, $_;
        last;
    }
    push @display, $_;
}
close MYFILE;

open (MYFILE, ">./display.lua");
foreach my $line (@display) {
    print MYFILE $line;
}
foreach my $text (@lua) {
    print MYFILE $text;
}
close MYFILE;