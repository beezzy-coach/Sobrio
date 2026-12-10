## Ticket

Closes #

## Ce que fait cette PR

<!-- 2 ou 3 phrases. Une capture d'écran si l'interface change. -->

## Comment tester

1.

## Checklist

- [ ] `ruff check . && mypy app && pytest` (backend) et `npm run build` (frontend) passent
- [ ] `ctest` passe dans `gateway/build` et `firmware/build-host` si le ticket touche au C/C++
- [ ] Le `TODO (SOB-0XX)` et le `@pytest.mark.skip` du ticket sont retirés
- [ ] Les puissances sont en kW et les énergies en kWh, les horodatages en UTC (règle R-01)
- [ ] Pas de secret commité
