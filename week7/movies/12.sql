SELECT DISTINCT title FROM movies JOIN stars ON stars.movie_id = movies.id JOIN people ON person_id = people.id
WHERE people.name IN ('Bradley Cooper', 'Jennifer Lawrence')
GROUP BY title
HAVING COUNT(people.name) = 2;
