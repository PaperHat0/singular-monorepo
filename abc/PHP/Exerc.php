<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
    <form onsubmit="somar()">
        <input type="number" name="n1">
        <button type="submit">Enviar</button>
    </form>
    
    <?php
        function somar($n1){
            if ($n1 > 0)
            {
                echo("Valor Positivo.");
            }
            else
            {
                if ($n1 < 0)
                {
                    echo("Valor Negativo.");
                }
                else
                {
                    echo("Igual a Zero.");
                }
            }
        }
    ?>
</body>
</html>