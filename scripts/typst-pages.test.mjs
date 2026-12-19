import { test } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, writeFileSync, readFileSync, existsSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { generatePages, loadCatalogue, parsePages } from './typst-pages.mjs';

const catalogue = [{ id: 'cours-langages', titre: 'Langages réguliers' }, { id: 'td-langage', titre: 'TD : Langages réguliers' }];

test('Le menu versionné peut être généré avec le catalogue versionné', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-menu-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), readFileSync(new URL('../pages-typst.md', import.meta.url)));
    const savedCatalogue = JSON.parse(readFileSync(new URL('../typst-catalogue.json', import.meta.url), 'utf8'));
    generatePages(root, savedCatalogue);
    assert.equal(existsSync(join(root, 'docs/typst/navigation.json')), true);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Un catalogue distant en retard conserve les nouvelles pages versionnées et actualise les titres connus', async t => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-catalogue-'));
  try {
    writeFileSync(join(root, 'typst-catalogue.json'), JSON.stringify([
      { id: 'tp-automates', titre: 'Ancien titre' },
      { id: 'tp-cyk', titre: 'TP CYK' },
    ]));
    writeFileSync(join(root, 'pages-typst.md'), '- TP\n  - tp-automates: cor\n  - tp-cyk\n');
    t.mock.method(globalThis, 'fetch', async () => ({ ok: true, json: async () => [
      { id: 'tp-automates', titre: 'TP Automates' },
      { id: 'autre-tp', titre: 'Autre TP' },
    ] }));
    const loaded = await loadCatalogue(root);
    assert.deepEqual(loaded, [
      { id: 'tp-automates', titre: 'TP Automates' },
      { id: 'tp-cyk', titre: 'TP CYK' },
      { id: 'autre-tp', titre: 'Autre TP' },
    ]);
    generatePages(root, loaded);
    const cyk = readFileSync(join(root, 'docs/typst/tp/tp-cyk.mdx'), 'utf8');
    assert.match(cyk, /title: "TP 2 – CYK"/);
    assert.match(cyk, /correction=\{false\}/);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Le menu respecte les rubriques, leur ordre et les corrigés explicitement demandés', () => {
  const categories = parsePages('# Mes cours\n\n- Langages :\n  - cours-langages\n  - [TD langages](td-langage): cor\n- Graphes :\n  - parcours\n');
  assert.deepEqual(categories, [
    { id: 'langages', title: 'Langages', children: [{ id: 'cours-langages', title: undefined, correction: false }, { id: 'td-langage', title: 'TD langages', correction: true }] },
    { id: 'graphes', title: 'Graphes', children: [{ id: 'parcours', title: undefined, correction: false }] },
  ]);
});

test('Un menu incorrect est refusé au lieu de produire des routes ambiguës', () => {
  for (const input of [
    '- Langages :\n',
    '  - cours-langages\n',
    '- Langages :\n  - td-langage: correction\n',
    '- Langages :\n  - ../secret\n',
    '- Langages :\n  - td-langage\n  - td-langage: cor\n',
    '- Algèbre :\n  - premier\n- Algebre :\n  - second\n',
  ]) assert.throws(() => parsePages(input));
});

test('La génération produit des pages sans titre visible et retire les documents supprimés du menu', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-pages-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), '- Langages :\n  - cours-langages\n  - td-langage: cor\n');
    generatePages(root, catalogue);
    const course = readFileSync(join(root, 'docs/typst/langages/cours-langages.mdx'), 'utf8');
    const td = readFileSync(join(root, 'docs/typst/langages/td-langage.mdx'), 'utf8');
    assert.match(course, /hide_title: true/);
    assert.match(course, /typst: true/);
    assert.match(course, /^slug: \/cours-langages$/m);
    assert.match(course, /correction=\{false\}/);
    assert.match(course, /title: "Langages réguliers"/);
    assert.match(td, /title: "TD : Langages réguliers"/);
    assert.match(td, /sidebar_custom_props: \{cor: true\}/);
    assert.match(td, /correction=\{true\}/);
    writeFileSync(join(root, 'pages-typst.md'), '- Langages :\n  - td-langage: cor\n');
    generatePages(root, catalogue);
    assert.equal(existsSync(join(root, 'docs/typst/langages/cours-langages.mdx')), false);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Un identifiant inconnu ne remplace pas silencieusement le titre Typst', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-pages-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), '- Langages :\n  - inconnu\n');
    assert.throws(() => generatePages(root, catalogue), /absent du catalogue/);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Les menus de navigation et les catégories imbriquées suivent le Markdown', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-navigation-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), '- Langages\n  - Langages réguliers\n    - cours-langages\n    - Exercices\n      - td-langage: cor\n- Graphes\n  - parcours\n');
    generatePages(root, [...catalogue, { id: 'parcours', titre: 'Parcours de graphes' }]);
    const navigation = JSON.parse(readFileSync(join(root, 'docs/typst/navigation.json'), 'utf8'));
    assert.deepEqual(navigation, {
      sidebars: {
        langages: [{ type: 'category', label: 'Langages réguliers', collapsed: true, items: [
          { type: 'doc', id: 'typst/langages/langages-reguliers/cours-langages' },
          { type: 'category', label: 'Exercices', collapsed: true, items: [{ type: 'doc', id: 'typst/langages/langages-reguliers/exercices/td-langage' }] },
        ] }],
        graphes: [{ type: 'doc', id: 'typst/graphes/parcours' }],
      },
      navbar: [
        { type: 'docSidebar', sidebarId: 'langages', label: 'Langages', position: 'left' },
        { type: 'docSidebar', sidebarId: 'graphes', label: 'Graphes', position: 'left' },
      ],
    });
    const category = JSON.parse(readFileSync(join(root, 'docs/typst/langages/langages-reguliers/_category_.json'), 'utf8'));
    assert.equal(category.label, 'Langages réguliers');
    assert.equal(category.position, 1);
    assert.equal(category.collapsed, true);
    const course = readFileSync(join(root, 'docs/typst/langages/langages-reguliers/cours-langages.mdx'), 'utf8');
    assert.match(course, /title: "Langages réguliers"/);
    assert.match(course, /sidebar_position: 1/);
    const td = readFileSync(join(root, 'docs/typst/langages/langages-reguliers/exercices/td-langage.mdx'), 'utf8');
    assert.match(td, /^slug: \/td-langage$/m);
    assert.match(td, /correction=\{true\}/);
    assert.equal(existsSync(join(root, 'docs/typst/graphes/parcours.mdx')), true);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Les sauts de niveau et les collisions entre catégories et documents sont refusés', () => {
  for (const input of [
    '- Langages\n    - td-langage\n',
    '- Langages\n   - td-langage\n',
    '- Langages\n  - Cours\n    - td-langage\n  - Cours\n    - cours-langages\n',
    '- Langages\n  - td-langage\n    - cours-langages\n  - td-langage: cor\n',
  ]) assert.throws(() => parsePages(input));
});

test('Le menu mélange les PDF Typst, les pages existantes et les liens externes', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-mixed-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), '- Langages\n  - cours-langages\n  - [Résumé de cours](doc:langages/reguliers/poly_reguliers)\n  - [Exercices interactifs](https://fortierq.github.io/automates)\n');
    generatePages(root, catalogue);
    const navigation = JSON.parse(readFileSync(join(root, 'docs/typst/navigation.json'), 'utf8'));
    assert.deepEqual(navigation.sidebars.langages, [
      { type: 'doc', id: 'typst/langages/cours-langages' },
      { type: 'doc', label: 'Résumé de cours', id: 'langages/reguliers/poly_reguliers' },
      { type: 'link', label: 'Exercices interactifs', href: 'https://fortierq.github.io/automates' },
    ]);
    assert.equal(existsSync(join(root, 'docs/typst/langages/cours-langages.mdx')), true);
    assert.equal(existsSync(join(root, 'docs/typst/langages/langages')), false);
    for (const target of ['doc:../secret', 'javascript:alert', 'doc:/absolu']) {
      assert.throws(() => parsePages(`- Langages\n  - [Invalide](${target})\n`));
    }
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('Langages conserve les documents publiés et le lien interactif', () => {
  const menu = parsePages(readFileSync(new URL('../pages-typst.md', import.meta.url), 'utf8')).find(item => item.title === 'Langages');
  assert.equal(menu.title, 'Langages');
  assert.deepEqual(menu.children.filter(item => item.children).map(item => item.title), ['Langages réguliers', 'Automates', 'Théorème de Kleene', 'Grammaire', 'Centrale 2022']);
  const entries = menu.children.flatMap(item => item.children || [item]);
  assert.deepEqual(entries.map(item => item.id), [
    'cours-langages', 'langages/reguliers/qcm_reguliers', 'td-langage',
    'cours-automates', 'td-automate', 'langages/automate/poly_automate', 'langages/automate/qcm_automate',
    'cours-kleene', 'langages/kleene/qcm_kleene', 'td-kleene', 'langages/kleene/poly_kleene',
    'langages/grammaire/qcm_grammaire', 'langages/grammaire/grammaire', 'td-grammaire', 'langages/grammaire/poly_grammaire', 'langages/grammaire/ambigue',
    'langages/centrale22/centrale22', 'https://mpi-informatique.github.io/automates',
  ]);
  assert.deepEqual(entries.filter(item => item.correction).map(item => item.id), ['td-langage', 'td-automate', 'td-kleene', 'td-grammaire']);
});


test('La rubrique DS publie les langages unaires avec leur corrigé', () => {
  const menu = parsePages(readFileSync(new URL('../pages-typst.md', import.meta.url), 'utf8')).find(item => item.title === 'DS');
  assert.deepEqual(menu.children.find(item => item.id === 'langages-unaires'), {
    id: 'langages-unaires', title: 'DS 2 : Langages unaires', correction: true,
  });
  const catalogue = JSON.parse(readFileSync(new URL('../typst-catalogue.json', import.meta.url), 'utf8'));
  assert.equal(catalogue.find(item => item.id === 'langages-unaires')?.titre, 'Langages unaires');
});

test('La rubrique TP numérote automatiquement les TP dans cours/ sans modifier les autres rubriques', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-tp-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), '- TP\n  - tp-automates: cor\n  - tp-minimisation\n  - [Lien utile](https://example.com)\n  - tp-cyk\n- Langages\n  - cours-langages\n');
    generatePages(root, [
      { id: 'tp-automates', titre: 'TP – Automates' },
      { id: 'tp-minimisation', titre: "Minimisation d'un automate" },
      { id: 'tp-cyk', titre: 'TP – Algorithme CYK' },
      { id: 'cours-langages', titre: 'Langages réguliers' },
    ]);
    assert.match(readFileSync(join(root, 'docs/typst/tp/tp-automates.mdx'), 'utf8'), /title: "TP 1 – Automates"/);
    assert.match(readFileSync(join(root, 'docs/typst/tp/tp-minimisation.mdx'), 'utf8'), /title: "TP 2 – Minimisation d'un automate"/);
    assert.match(readFileSync(join(root, 'docs/typst/tp/tp-cyk.mdx'), 'utf8'), /title: "TP 3 – Algorithme CYK"/);
    assert.match(readFileSync(join(root, 'docs/typst/langages/cours-langages.mdx'), 'utf8'), /title: "Langages réguliers"/);
    const navigation = JSON.parse(readFileSync(join(root, 'docs/typst/navigation.json'), 'utf8'));
    assert.deepEqual(navigation.sidebars.tp[2], { type: 'link', label: 'Lien utile', href: 'https://example.com' });
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

test('La rubrique TP publie la déduction naturelle et l’inférence de type avec leurs corrigés', () => {
  const menu = parsePages(readFileSync(new URL('../pages-typst.md', import.meta.url), 'utf8')).find(item => item.title === 'TP');
  assert.deepEqual(menu.children, [
    { id: 'tp-automates', title: undefined, correction: true },
    { id: 'tp-cyk', title: undefined, correction: true },
    { id: 'tp-deduction-naturelle', title: undefined, correction: true },
    { id: 'tp-inference-type', title: undefined, correction: true },
  ]);
});

test('La rubrique Logique donne accès au TD et aux exercices de déduction naturelle', () => {
  const root = mkdtempSync(join(tmpdir(), 'mpi-typst-logique-'));
  try {
    writeFileSync(join(root, 'pages-typst.md'), readFileSync(new URL('../pages-typst.md', import.meta.url)));
    const catalogue = JSON.parse(readFileSync(new URL('../typst-catalogue.json', import.meta.url), 'utf8'));
    generatePages(root, catalogue);
    const navigation = JSON.parse(readFileSync(join(root, 'docs/typst/navigation.json'), 'utf8'));
    assert.deepEqual(navigation.sidebars.logique[1], {
      type: 'doc',
      id: 'typst/logique/td-logique-propositionnelle',
    });
    const td = readFileSync(join(root, 'docs/typst/logique/td-logique-propositionnelle.mdx'), 'utf8');
    assert.match(td, /<TypstPdf id=\{"td-logique-propositionnelle"\} .* correction=\{false\}/);
    assert.deepEqual(navigation.sidebars.logique.at(-1), {
      type: 'link',
      label: 'Exercices de déduction naturelle',
      href: 'https://mpi-informatique.github.io/deduction-naturelle/',
    });
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});
