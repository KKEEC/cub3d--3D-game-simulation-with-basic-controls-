int countplayer(char **map)
{
    int y;
    int x;
    int count;

    y = 0;
    x = 0;
    count = 0;
    while(map[y])
    {
        x = 0;
        while(map[y][x])
        {
            if (map[y][x] == 'N' || map[y][x] == 'S'
                || map[y][x] == 'E' || map[y][x] == 'W')
                {
                    count++;
                }
            x++;
        }
        y++;
    }
    return (count);
}