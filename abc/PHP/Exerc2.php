<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
    <form onsubmit="tabuada()">
        <input type="number" name="n1">
        <button type="submit">Enviar</button>
    </form>
    
    <?php
        function tabuada($n1){
            for($i = 1; $i <=10;$i++)
            {
                $r = $n1 * $i;
                echo("<h3>$n1 + $i = $r</h3>"); 
            }
        }
    ?>
</body>
</html>