<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
    <form>
        <label for="servico">Excolha a operação:</label>
        <select id="conta" name="conta" required>
            <option value="">Selecione</option>
            <option value="adiçao">Adição</option>
            <option value="subtraçao">Subtração</option>
            <option value="multiplicaçao">Multiplicação</option>
            <option value="divisao">Divisão</option>
         </select>
        <input type="number" name="n1"> <input type="number" name="n2">
        <button type="submit">Enviar</button>
    </form>
    
    <?php
        function operacao($conta, $n1, $n2){
            if($conta == "adiçao")
            {
                return $n1 + $n2;
            }
            else
            {
                if($conta == "subtraçao")
                {
                    return $n1 - $n2;
                }
                else
                {
                    if($conta == "multiplicaçao")
                    {
                        return $n1 * $n2;
                    }
                    else
                    {
                        if($conta == "divisao")
                        {
                            return $n1 / $n2;
                        }
                    }
                }
            }
        }

        if($_GET)
        {
            $x = (string) $_GET["conta"]; $c = (int) $_GET["n1"];
            $v= (int) $_GET["n2"]; $r = operacao($x, $c, $v);
            echo("<h3>A resposta é: $r</h3>");
        }
    ?>
</body>
</html>