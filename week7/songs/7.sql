SELECT AVG(energy) AS average_energy FROM
(SELECT songs.name, energy FROM songs JOIN artists on artist_id = artists.id WHERE artists.name = 'Drake');
